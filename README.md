# Nginx Config Tool

Nginx Config Tool 是一款基于 Qt Widgets 与 C++17 开发的跨平台桌面工具，用于管理本地及远程 Nginx 配置。

项目将站点配置编辑、语法检查、运行控制、日志查看、状态监控、备份恢复和多目标部署集中在一个图形界面中，适合需要频繁维护 Nginx 配置，但希望减少手工编辑文件和重复命令操作的开发、测试及运维场景。

> 当前版本：`0.1.0`。项目已具备可构建、可运行的核心本地工作流；远程功能已实现主要代码路径，但仍需在更多真实目标环境中持续验证。

## 功能特性

### 配置管理

- 加载、创建、编辑、保存和删除 Nginx 站点配置
- 管理 Server、Location、Upstream 和 SSL 配置
- 支持配置目录导入
- 支持配置归档导入与导出
- 保存配置时创建备份，并支持从备份恢复
- 提供自签名证书生成入口

### Nginx 运行控制

- 执行 `nginx -t` 配置语法检查
- 启动、停止和重启 Nginx
- 重载 Nginx 配置
- 自动探测 Nginx 版本和运行状态

### 日志与监控

- 查看访问日志与错误日志
- 支持日志刷新、过滤及状态反馈
- 通过 `stub_status` 获取运行指标
- 使用 SQLite 保存监控历史并以图表展示
- 默认监控地址为 `http://127.0.0.1/nginx_status`

### 远程管理

- 新增、切换、删除和持久化远程连接
- 通过系统 `ssh` / `scp` 读取和写入远程配置
- 支持远程备份、恢复及配置归档导入导出
- 支持将当前配置部署到多个目标连接
- 当前推荐使用 SSH 公钥认证；现有 shell 实现不支持密码认证流程

### 桌面界面

- 深色科技风统一主题
- 欢迎页与仪表盘式工作区
- 统一的按钮图标和状态标签语义
- 站点、连接和工作区分区导航
- 中文、英文翻译资源及语言偏好保存

### 构建与发布

- Windows x64 Release 包，包含 Qt Platform 插件和 VC++ 运行库
- Linux x64 Release 包，包含 Qt 运行库及 Platform 插件
- 麒麟 Linux x64 原生打包脚本
- Linux ARM64 原生打包脚本

## 技术栈

| 分类 | 技术 |
|---|---|
| 开发语言 | C++17 |
| 客户端框架 | Qt 5.12+，Qt Widgets |
| Qt 模块 | Core、Widgets、Network、Sql、Test、LinguistTools |
| 本地存储 | SQLite（监控历史） |
| 配置持久化 | QSettings（界面偏好、连接信息） |
| 远程通信 | 系统 `ssh` / `scp` |
| 构建系统 | CMake 3.16+ |
| 测试框架 | Qt Test、CTest |
| Windows 工具链 | Visual Studio 2022 Build Tools、NMake、`windeployqt` |
| Linux 工具链 | GCC/Clang、CMake、qmake、原生系统打包脚本 |
| 缓存 / 消息队列 | 本项目不涉及 |
| 后端 API | 本项目为桌面客户端，不包含独立后端 API 服务 |

## 系统架构

```mermaid
flowchart LR
    User[用户] --> UI[Qt Widgets 界面]
    UI --> Core[核心业务层]
    UI --> SSH[SSH 连接层]

    Core --> Model[配置模型与序列化]
    Core --> Local[本地 Nginx 控制器]
    Core --> Remote[远程 Nginx 控制器]
    Core --> Backup[备份与归档]
    Core --> Monitor[状态轮询与监控历史]

    Local --> NginxLocal[本地 Nginx]
    Remote --> SSH
    SSH --> Tools[系统 ssh / scp]
    Tools --> NginxRemote[远程 Nginx 主机]
    Monitor --> SQLite[(SQLite)]
    UI --> Settings[(QSettings)]
```

项目采用分层结构。UI 通过 `INginxController` 抽象驱动本地和远程操作，配置模型、备份、监控等逻辑集中在核心层，避免直接散落在界面组件中。当前 `MainWindow` 仍承担较多流程编排职责，是后续架构优化的重点。

## 项目目录结构

```text
NginxTools/
├── resources/                 # QSS、图标、翻译和配置模板
├── scripts/                   # Windows、Linux、麒麟和 ARM64 打包脚本
├── src/
│   ├── app/                   # 应用入口及可执行目标
│   ├── common/                # 常量和公共工具
│   ├── core/
│   │   ├── backup/            # 备份与归档
│   │   ├── controller/        # 本地/远程控制器
│   │   ├── model/             # Nginx 配置模型与序列化
│   │   └── monitor/           # 状态轮询与监控历史
│   ├── ssh/                   # SSH 调用、认证信息与连接持久化
│   └── ui/                    # Qt Widgets 界面、模型和组件
├── tests/                     # Qt Test 单元测试
├── docs/                      # 打包、UI、审计和远程验证文档
├── CMakeLists.txt             # 根构建配置
├── DESIGN.md                  # 架构设计说明
├── TODO.md                    # 当前任务与风险清单
└── README.md                  # 项目说明
```

构建目录与 `dist/` 发布目录属于生成产物，不建议提交到源码仓库，具体规则请根据项目的 `.gitignore` 实际配置确认。

## 环境要求

### 运行发布包

- Windows x64：Windows 10/11 或兼容环境，具体最低版本待补充
- Linux x64：建议使用与打包环境相同或兼容的发行版
- 麒麟 Linux x64：应在目标麒麟版本上原生构建和验证
- Linux ARM64：应在 ARM64 原生环境或匹配的交叉构建环境中构建
- 执行本地管理功能时，目标机器需安装 Nginx
- 使用远程功能时，本机需能调用 `ssh` 和 `scp`，目标机需启用 OpenSSH Server

发布包会携带主要 Qt 动态库和 Platform 插件，但 Linux 的 glibc、动态加载器等基础系统库不会打包。不同操作系统和 CPU 架构必须分别构建，不能混用发布包。

### 源码构建

- CMake `3.16+`
- 支持 C++17 的编译器
- Qt `5.12+`
- Qt 组件：Core、Widgets、Network、Sql、Test、LinguistTools
- Windows：Visual Studio 2022 Build Tools、PowerShell
- Linux：GCC 或 Clang、qmake，以及常用 ELF 工具（根据打包脚本和发行版补充）

当前已验证的 Windows 构建组合为 Visual Studio 2022 Build Tools、Qt 5.12.0 `msvc2017_64`、CMake 和 NMake Makefiles。

## 快速开始

### 1. 克隆仓库

仓库地址待补充：

```bash
git clone <repository-url>
cd NginxTools
```

### 2. Windows 构建

以下示例路径与仓库当前脚本使用的 Qt 版本一致。若 Qt 安装位置不同，请修改为实际路径。

```powershell
cmake -S . -B build-release-win -G "NMake Makefiles" `
  -DQt5_DIR="C:/Qt/Qt5.12.0/5.12.0/msvc2017_64/lib/cmake/Qt5" `
  -DBUILD_TESTS=ON

cmake --build build-release-win
```

也可以使用仓库内脚本：

```bat
scripts\configure-release-win.bat
scripts\build-release-win.bat
```

启动开发构建：

```powershell
./build-release-win/src/app/nginx-tools.exe
```

### 3. Linux 构建

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=ON
cmake --build build -j"$(nproc)"
./build/src/app/nginx-tools
```

如果 CMake 无法找到 Qt，请根据本机安装位置设置 `CMAKE_PREFIX_PATH` 或 `Qt5_DIR`。

### 4. 数据初始化

本项目不需要独立数据库服务，也没有手工初始化 SQL。监控功能首次写入数据时会自动创建 `runtime-data/monitor-history.sqlite` 或按活动连接生成对应的 SQLite 文件。

### 5. 准备 Nginx

本地控制功能需要能够找到 Nginx 可执行文件，并需要对目标配置目录和运行命令拥有适当权限。Nginx 的具体安装路径和权限配置请根据实际操作系统调整。

## 配置说明

项目当前没有 `.env`、`config.yaml` 或独立服务端配置文件。主要配置来源如下：

| 配置项 | 说明 | 默认值 | 是否必填 |
|---|---|---|---|
| Nginx 可执行文件 | 本地启动、停止、检查及重载使用 | 自动探测或 `nginx` | 本地控制时必填 |
| 本地配置目录 | 本地站点配置读取和保存位置 | 根据平台和探测结果确定 | 本地配置管理时必填 |
| 远程配置目录 | 远程 Nginx 配置目录 | `/etc/nginx/conf.d` | 远程管理时必填 |
| 监控地址 | 本地 `stub_status` 地址 | `http://127.0.0.1/nginx_status` | 使用监控时必填 |
| 监控刷新间隔 | 状态轮询周期 | `3000 ms` | 否 |
| 备份保留数量 | 单个目标默认保留数量 | `20` | 否 |
| 监控数据库 | SQLite 历史数据文件 | `runtime-data/*.sqlite` | 否，自动创建 |
| 远程主机与端口 | SSH 目标地址 | 由用户在连接对话框填写 | 远程管理时必填 |
| SSH 用户与私钥 | 公钥认证信息 | 由用户填写 | 远程管理时必填 |
| 界面和语言偏好 | 窗口状态、语言等 | 由 QSettings 管理 | 否 |

连接信息、窗口状态和语言偏好由 `QSettings` 保存，其具体文件位置取决于操作系统和 Qt 的平台实现。

## 使用说明

1. 启动程序后，在欢迎页选择进入工作区、添加远程连接或导入配置。
2. 在左侧连接区域选择本机或远程目标。
3. 从站点列表选择已有站点，或创建新站点。
4. 在 Basic、Locations、SSL 等标签页编辑配置。
5. 保存前使用 `Test Config` 执行 `nginx -t`。
6. 配置检查通过后执行 `Reload`，使变更生效。
7. 在 Logs、Monitor 和 Backups 标签页查看日志、指标及备份。
8. 通过 `File` 菜单导入或导出配置归档。
9. 通过 `Tools -> Deploy Current Config` 选择多个目标并执行部署。

远程操作前，建议先在终端验证公钥登录：

```bash
ssh -i /path/to/private_key user@host
```

完整远程验证步骤见 [docs/REMOTE_VALIDATION.md](docs/REMOTE_VALIDATION.md)。

## API 文档

本项目是本地桌面客户端，不提供 HTTP 后端 API，因此没有独立的 REST API 文档。

代码内部通过 `INginxController` 统一抽象本地和远程 Nginx 操作。若后续增加服务端 API，应同步补充接口路径、鉴权方式、请求参数、响应格式和错误码文档。

## 数据库说明

项目仅使用嵌入式 SQLite 保存 Nginx 监控历史，不需要部署独立数据库服务。

当前监控表为 `nginx_status`，主要记录：

- 采集时间
- 活跃连接数
- 接受连接数
- 已处理连接数
- 请求总数

表结构由程序在运行时自动创建，相关实现位于 `src/core/monitor/monitor_history.cpp`。项目不包含传统数据库迁移脚本；如后续调整表结构，建议引入明确的 schema 版本和迁移机制。

## 测试

项目使用 Qt Test 与 CTest。默认构建选项 `BUILD_TESTS` 为 `ON`。

```bash
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

当前测试覆盖配置模型、序列化与导入、备份与归档、监控历史、连接持久化、本地控制器、SSH 参数校验和集群管理等核心逻辑。

仓库审计文档记录过 `17/17` 自动化测试通过的结果；由于操作系统、Qt 和工具链可能不同，请以当前环境实际执行结果为准。真实远程 SSH、Nginx 权限及主要 UI 流程仍需要手工验证。

## 构建与发布

### Windows x64

```powershell
./scripts/package-windows.ps1
```

默认输出：

```text
dist/windows/nginx-tools/
dist/windows/nginx-tools-windows-x64.zip
```

脚本会调用 `windeployqt`，并检查以下关键依赖：

- `Qt5Core.dll`
- `Qt5Widgets.dll`
- `platforms/qwindows.dll`
- `qt.conf`
- VC++ Runtime

### Linux x64

```bash
chmod +x scripts/package-linux.sh
./scripts/package-linux.sh
```

启动打包结果时应使用包装脚本：

```bash
cd dist/linux/nginx-tools-linux
./run-nginx-tools.sh
```

包装脚本会设置打包后的 Qt 库和插件路径。不要直接绕过包装脚本启动二进制文件。

### 麒麟 Linux x64

```bash
chmod +x scripts/package-kylin.sh
./scripts/package-kylin.sh
```

建议在目标麒麟系统或兼容构建环境中原生生成并验证发布包。

### Linux ARM64

```bash
chmod +x scripts/package-arm64-linux.sh
./scripts/package-arm64-linux.sh
```

ARM64 包必须在 ARM64 原生环境或正确配置的交叉编译环境中构建。完整说明见 [docs/PACKAGING.md](docs/PACKAGING.md)。

### Docker 与 CI/CD

仓库当前未提供 Dockerfile、Docker Compose 或 CI/CD 工作流。桌面客户端通常应按目标操作系统和 CPU 架构分别构建；如后续引入自动发布，建议为 Windows x64、Linux x64、麒麟 Linux 和 Linux ARM64 建立独立流水线。

## 日志与排错

### 日志位置

- Nginx 访问日志和错误日志：由目标 Nginx 配置决定
- 应用监控历史：`runtime-data/*.sqlite`
- 应用自身独立日志文件：当前未配置，待补充
- 构建和测试日志：由执行命令或 CI 环境决定

### 常见问题

#### Windows 提示缺少 Qt Platform Plugin

确认程序目录存在：

```text
platforms/qwindows.dll
qt.conf
```

建议使用 `scripts/package-windows.ps1` 生成的完整目录或 ZIP，不要只复制 `nginx-tools.exe`。

#### Linux 提示无法加载 `xcb` Platform Plugin

请通过 `run-nginx-tools.sh` 启动，并确认 `plugins/platforms/` 和 `lib/` 目录完整。Linux 包应在与目标系统兼容的发行版上构建，以降低 glibc 和系统图形库 ABI 不兼容风险。

#### 提示找不到 Nginx 可执行文件

确认 Nginx 已安装并位于 `PATH`，或根据实际项目配置补充可执行文件路径。还需要检查当前用户是否拥有读取配置、写入配置和控制 Nginx 进程的权限。

#### `nginx -t` 或 Reload 失败

先查看界面返回的完整命令输出，再检查：

- 配置语法和引用文件路径
- 证书、日志和静态资源路径
- 当前用户权限
- Nginx 主配置是否包含目标 `conf.d` 目录

#### 远程连接失败

检查本机的 `ssh` / `scp` 是否可用、目标端口是否开放、公钥权限是否正确，并先使用命令行验证登录。当前实现不支持密码模式。

#### 监控无数据

确认目标 Nginx 已启用 `stub_status`，且 `/nginx_status` 能从目标环境访问。远程监控还可能依赖目标机上的 `curl` 或 `wget`。

## 开发规范与贡献指南

1. Fork 仓库，或在内部仓库创建个人开发分支。
2. 从主开发分支创建功能分支，例如 `feature/site-search` 或 `fix/windows-package`。
3. 保持模块职责清晰，避免将新的业务逻辑继续集中到 `MainWindow`。
4. 新增功能时同步补充测试、异常处理和相关文档。
5. 在提交前完成构建、CTest 和必要的手工验证。
6. 提交清晰、范围单一的 Commit。
7. 发起 Pull Request / Merge Request，并在描述中说明变更内容、验证结果和已知风险。

具体分支策略、Commit 规范、代码格式化工具和评审规则待维护者补充。

## Roadmap

### 已完成

- Qt/CMake 跨平台工程结构
- 本地站点配置管理与 Nginx 控制
- Location、Upstream、SSL 编辑
- 日志、监控、备份和归档工作流
- 远程连接及主要远程配置操作
- 多目标配置部署入口
- 深色主题、欢迎页和仪表盘界面
- Windows、Linux、麒麟和 ARM64 打包脚本
- 核心逻辑自动化测试

### 进行中

- 真实远程环境端到端验证
- 远程异常诊断和反馈完善
- 剩余低频界面翻译覆盖
- UI 细节及复杂流程一致性优化

### 后续计划

- 继续拆分 `MainWindow`，降低界面编排层复杂度
- 增加远程控制和关键 UI 流程测试
- 优化 Upstream 与站点引用工作流
- 评估使用 `libssh2` 等库替代系统 `ssh` / `scp`
- 评估浅色主题或完整双主题支持
- 建立多平台 CI/CD 和正式版本发布流程

Roadmap 会随项目实际迭代调整，最新状态以 [TODO.md](TODO.md) 和 [docs/COMPLETION_AUDIT.md](docs/COMPLETION_AUDIT.md) 为准。

## 相关文档

- [架构设计](DESIGN.md)
- [任务清单](TODO.md)
- [界面规范](docs/UI_SPEC.md)
- [打包说明](docs/PACKAGING.md)
- [远程验证指南](docs/REMOTE_VALIDATION.md)
- [完成度审计](docs/COMPLETION_AUDIT.md)

## 许可证

License 待补充。在许可证明确之前，请勿默认本项目可以用于再分发或商业用途。

## 维护者

维护者及联系方式待补充。
