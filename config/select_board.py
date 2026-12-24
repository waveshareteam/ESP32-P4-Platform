"""Generate only the selected application's devices from the released board."""

import os
from pathlib import Path
import subprocess
import sys

import yaml


# The device groups in firmware/manifest.json. Two other kits share NANO.
PROFILES = {
    "esp32_p4_nano": ["wifi-eth-16"],
    "esp32_p4_wifi6": ["wifi-32"],
    "esp32_p4_eth": ["eth-32"],
    "esp32_p4_wifi6_poe_eth": ["wifi-eth-32"],
    "esp32_p4_pico": ["offline-32"],
    "esp32_p4_core_dev_kit": ["offline-32", "core-dev-kit"],
}


def read(path):
    return yaml.safe_load(path.read_text(encoding="utf-8"))


def generate(project, build, features):
    selected = read(project / "components/gen_bmgr_codes/gen_board_metadata.yaml")["board"]
    # CI v1 passes one example board to every job. Its factory job has a
    # different default (32 MB Wi-Fi only) and exports FACTORY_IDF.
    if "factory" in features and os.getenv("FACTORY_IDF") and os.getenv("BOARD") == selected == "esp32_p4_nano":
        selected = "esp32_p4_wifi6"
    if selected not in PROFILES:
        raise SystemExit(f"Unsupported platform board: {selected}")
    managed = project / "managed_components"
    package = managed / "waveshare__waveshare_boards"
    if str(read(package / "idf_component.yml")["version"]) != "0.4.1":
        raise SystemExit("Expected waveshare/waveshare_boards 0.4.1")
    source = package / "boards" / selected
    info = read(source / "board_info.yaml")
    if info["board"] != selected or info["chip"] != "esp32p4":
        raise SystemExit("Board metadata mismatch")
    devices = {d["name"]: d for d in read(source / "board_devices.yaml")["devices"]}
    peripherals = {p["name"]: p for p in read(source / "board_peripherals.yaml")["peripherals"]}
    defaults = []
    # Keep the native network stacks and their event lifetimes. Some boards
    # (notably NANO) expose Hosted wiring as defaults, not as a device.
    if "ethernet" in features and "ethernet" in devices:
        eth = devices["ethernet"]["config"]
        defaults.extend([
            f"CONFIG_EXAMPLE_ETH_MDC_GPIO={eth['smi_gpio']['mdc_num']}",
            f"CONFIG_EXAMPLE_ETH_MDIO_GPIO={eth['smi_gpio']['mdio_num']}",
            f"CONFIG_EXAMPLE_ETH_PHY_RST_GPIO={eth['phy_config']['reset_gpio_num']}",
            f"CONFIG_EXAMPLE_ETH_PHY_ADDR={eth['phy_config']['phy_addr']}",
        ])
    if "wifi" in features and "wifi" in PROFILES[selected][0]:
        hosted = source / "sdkconfig.defaults.hosted"
        if not hosted.exists():
            hosted = source / "sdkconfig.defaults.board"
        lines = hosted.read_text(encoding="utf-8").splitlines()
        if "CONFIG_SLAVE_IDF_TARGET_ESP32C6=y" not in lines:
            raise SystemExit(f"{selected} requires the C6 Hosted profile")
        defaults.append("CONFIG_SLAVE_IDF_TARGET_ESP32C6=y")
        if "wireless" in devices:
            radio = devices["wireless"]
            if radio["chip"] != "esp32c6":
                raise SystemExit("The single-band PoE profile requires ESP32-C6")
            pins = radio["config"]
            # Hosted 2.x calls the high-low-high reset sequence ACTIVE_HIGH.
            if pins["sdio_slot"] != 1 or pins["bus_width"] != 4 or pins["reset_pulse_level"] != 0:
                raise SystemExit("Unexpected C6 transport")
            prefix = "ESP_HOSTED_HOST_SDIO_PIN" if "server" in features else "ESP_HOSTED_PRIV_SDIO_PIN"
            for key in ("cmd", "clk", "d0", "d1", "d2", "d3"):
                suffix = "" if "server" in features else (
                    "_4BIT_BUS_SLOT_1" if key in ("d1", "d2", "d3") else "_SLOT_1")
                defaults.append(f"CONFIG_{prefix}_{key.upper()}{suffix}={pins[key + '_gpio']}")
            reset = "HOST_RESET_GPIO" if "server" in features else "SDIO_GPIO_RESET_SLAVE"
            clock = "HOST_SDIO_CLK_KHZ" if "server" in features else "SDIO_CLOCK_FREQ_KHZ"
            defaults.extend([f"CONFIG_ESP_HOSTED_{reset}={pins['reset_gpio']}",
                             f"CONFIG_ESP_HOSTED_{clock}={pins['clock_khz']}"])
        if "server" not in features:  # The video server resolves Hosted 3.x.
            defaults.extend(line for line in lines if line.startswith("CONFIG_ESP_HOSTED_"))
    # Do not inherit the board-wide Flash, partition or chip revision defaults.
    # Each project supplies these, including the explicit pre-v3 profile.
    used = {"i2c_master"}
    wanted = set()
    i2c = peripherals["i2c_master"]["config"]
    i2c.update(enable_internal_pullup=False, intr_priority=0, glitch_count=0)
    if "tools" in features or "server" in features:
        i2c.update(port=0, glitch_count=7)
    if "tools" in features:
        defaults.extend(f"CONFIG_EXAMPLE_I2C_MASTER_{key.upper()}={value}"
                        for key, value in i2c["pins"].items())
    if "display" in features:
        used.update(["ldo_mipi", "dsi_display"])
        peripherals["ldo_mipi"]["config"]["adjustable"] = 0
        wanted.update(["display_lcd", "lcd_touch", "lcd_brightness"])
        # The application supplies the panel factory for the selected DSI
        # accessory. Its driver, not Board Manager, owns DMA2D.
        lcd = devices["display_lcd"]
        lcd.pop("depends_on", None)
        lcd.pop("dependencies", None)
        lcd["config"]["dpi_config"]["flags"] = {"use_dma2d": False}
        devices["lcd_touch"]["config"]["io_i2c_config"]["scl_speed_hz"] = 400000
    if "audio" in features and "audio_dac" in devices:
        peripherals["gpio_pa_control"]["config"].update(pull_up=False, pull_down=False)
        used.update(["i2s_audio_in", "i2s_audio_out", "gpio_pa_control"])
        wanted.update(["audio_dac", "audio_adc"])
        # The platform opens standard Philips I2S at 16 kHz, not the board
        # pack's alternative 24 kHz TDM profile. Keep the selected board pins.
        for direction in ("in", "out"):
            stream = peripherals["i2s_audio_" + direction]
            stream["format"] = "std-" + direction
            cfg = stream["config"]
            cfg.pop("total_slot", None)
            cfg.update(slot_mask="I2S_STD_SLOT_BOTH", sample_rate_hz=16000)
        for name in ("audio_dac", "audio_adc"):
            for link in devices[name]["peripherals"]:
                if "i2c_name" in link:
                    link["frequency"] = 100000
                if "pa_name" in link:
                    link.pop("gain", None)
    elif "audio" in features and "display" not in features:
        raise SystemExit(f"{selected} does not have an audio codec")
    if "sd" in features and "fs_sdcard" in devices:
        wanted.add("fs_sdcard")
        sd = devices["fs_sdcard"]
        sd.pop("power_ctrl_device", None)  # Platform powers the slot via LDO4.
        if "factory" in features:
            sd["config"]["vfs_config"]["allocation_unit_size"] = 65536
            sd["config"]["sub_config"]["slot_flags"] = 0
        else:
            slot = sd["config"]["sub_config"]
            slot.update(slot="SDMMC_HOST_SLOT_1", frequency="SDMMC_FREQ_DEFAULT",
                        slot_flags="SDMMC_SLOT_FLAG_INTERNAL_PULLUP")
            sd["config"]["vfs_config"]["allocation_unit_size"] = 16384
            defaults.append(f"CONFIG_EXAMPLE_SD_PWR_CTRL_LDO_IO_ID={slot['ldo_chan_id']}")
            for pin in ("clk", "cmd", "d0", "d1", "d2", "d3"):
                defaults.append(f"CONFIG_EXAMPLE_PIN_{pin.upper()}={slot['pins'][pin]}")
    elif "sd" in features and "factory" not in features:
        raise SystemExit(f"{selected} does not have a microSD slot")
    if "factory" in features:
        wanted.add("fs_spiffs")
    if "camera" in features:
        used.add("ldo_mipi")
        wanted.add("camera")
        camera = devices["camera"]
        camera["config"]["csi_config"].pop("xclk_config", None)
        for link in camera["peripherals"]:
            if "i2c_name" in link:
                link["frequency"] = 400000

    # Only files below the build directory are written. Never patch a
    # managed component or a user's bmgr selection in the source tree.
    board = build / selected
    board.mkdir(parents=True, exist_ok=True)

    if "server" in features:
        # Keep the original video server's optional DVP/SPI paths. Only the
        # shared SCCB pins and CSI controls come from the selected board.
        csi = devices["camera"]["config"]["csi_config"]
        pins = dict(i2c["pins"], reset=csi["reset_io"], pwdn=csi["pwdn_io"])
        symbols = [f"config P4_CAMERA_{k.upper()}\n    int\n    default {v}\n"
                   for k, v in pins.items()]
        (board / "Kconfig.projbuild").write_text("\n".join(symbols), encoding="utf-8")
    (board / "sdkconfig.defaults.board").write_text("\n".join(defaults) + "\n", encoding="utf-8")

    def write(filename, data):
        (board / filename).write_text(yaml.safe_dump(data, sort_keys=False), encoding="utf-8")

    write("board_info.yaml", info)
    write("board_peripherals.yaml", {"peripherals": [peripherals[k] for k in sorted(used)]})
    write("board_devices.yaml", {"devices": [devices[k] for k in sorted(wanted)]})
    if "factory" in features:
        presets = " ".join(f"config/{key}.defaults" for key in PROFILES[selected])
        (build / "factory.cmake").write_text(
            f"list(APPEND SDKCONFIG_DEFAULTS {presets})\n", encoding="utf-8")
    tool = managed / "espressif__esp_board_manager/gen_bmgr_config_codes.py"
    subprocess.run([sys.executable, str(tool), "--project-dir", str(build),
                    "-b", str(board)], check=True)


if __name__ == "__main__":
    generate(Path(sys.argv[1]), Path(sys.argv[2]), set(sys.argv[3:]))
