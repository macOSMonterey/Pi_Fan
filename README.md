# Raspberry Pi PWM 风扇滑条控制

原生 X11 窗口程序，直接控制：

```text
/sys/class/thermal/cooling_device0/cur_state
```

窗口中可拖动滑条、点击轨道、使用鼠标滚轮或左右方向键切换 `0-4` 档。PWM 占空比直接读取风扇驱动暴露的 hwmon `pwm1` 输出值（`pwm1 / 255`），风扇转速读取对应的 `fanN_input`（RPM），每 250 ms 刷新；找不到实际数据时显示 `N/A`。程序不使用浏览器、Python、GTK 或 Qt，二进制本身不依赖任何动态库。

界面底部的 `AUTO BOOT LEVEL` 可以单独选择 `0-4` 中的开机档位。点击圆圈后，程序会保存 `/etc/fanctl-boot-level`，创建 systemd 主单元 `/etc/systemd/system/fanctl-fan-boot.service`，并在 `/etc/systemd/system/multi-user.target.wants/` 中建立启用链接。系统启动时会以 `--boot` 参数运行当前二进制，按保存的档位写入 `cur_state`。开机档位与当前运行档位相互独立。

## 选择文件

- 64 位 Raspberry Pi OS：`fanctl-ui-aarch64`
- 32 位 Raspberry Pi OS：`fanctl-ui-armhf`，兼容 ARMv6/ARMv7

先检查系统架构：

```bash
uname -m
```

输出 `aarch64` 使用 aarch64 版本；输出 `armv6l`、`armv7l` 或 `armv8l` 使用 armhf 版本。

## 安装与运行

以 64 位版本为例：

```bash
sudo install -m 755 fanctl-ui-aarch64 /usr/local/bin/fanctl-ui
fanctl-ui
```

直接用普通桌面用户启动即可，不需要手动输入 `sudo`。程序会先检测 `cur_state` 是否可写；没有写权限时自动使用 `sudo -A`，并弹出图形密码对话框，不会显示终端窗口。

认证成功后，程序会以提权方式重新启动图形界面，同时传入当前用户的 `DISPLAY` 和 `XAUTHORITY`，保证 X11/XWayland 连接正常。

如果希望完全取消每次认证，可选授予文件能力：

```bash
sudo setcap cap_dac_override=ep /usr/local/bin/fanctl-ui
```

## 注意事项

- 需要桌面环境提供 X11 或 XWayland；Raspberry Pi OS 的完整桌面版通常满足该条件。
- 图形密码对话框优先使用 `zenity`，也兼容 `yad`、`kdialog` 和常见 SSH askpass 工具。
- 主窗口使用自绘标题栏，不经过系统标题栏，因此不会出现最大化按钮；标题栏可拖动，右侧提供最小化和关闭按钮，并支持悬停反馈。
- 程序固定使用 `cooling_device0`。如果目标机器的风扇是其他编号，请修改源码中的 `FAN_PATH` 后重新编译。
- `cap_dac_override` 仅作用于这个固定路径的小型静态程序。卸载能力使用：

```bash
sudo setcap -r /usr/local/bin/fanctl-ui
```

## 从源码重新编译

在树莓派本机安装 `gcc`、`binutils` 和 `make` 后执行：

```bash
make
```

源码位于 `src/fanctl_ui.c`，启动入口为 `src/start_aarch64.S` 或 `src/start_arm.S`。
