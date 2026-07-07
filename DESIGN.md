# Nginx Config Tool - 架构设计说明

> 本文档描述当前项目的实际架构，而不是最初设想中的理想蓝图。

---

## 设计目标

项目的目标是提供一个桌面端 Nginx 配置管理工具，覆盖以下典型工作流：

- 查看并编辑站点配置
- 管理 Location、Upstream、SSL 配置
- 执行 `nginx -t`、`reload`、`start/stop/restart`
- 查看日志与监控状态
- 创建、查看、恢复备份
- 导入导出配置归档
- 管理远程连接
- 将当前配置批量部署到多个目标

## 当前架构分层

### 1. `common`

职责：

- 放置与业务无关的公共工具
- Nginx 输出解析
- 常量定义
- 平台与字符串辅助逻辑

典型内容：

- `constants.h`
- `nginx_utils.h/.cpp`

### 2. `core`

职责：

- 配置模型
- 本地/远程控制器
- 备份与归档
- 监控历史与状态轮询

主要子模块：

- `model/`
- `controller/`
- `backup/`
- `monitor/`

### 3. `ssh`

职责：

- 远程连接认证信息
- SSH 连接管理
- 连接持久化

当前实现状态：

- 远程操作建立在系统 `ssh` / `scp` 之上
- 当前构建推荐使用公钥认证
- 密码模式已在 UI 和逻辑上明确限制

### 4. `ui`

职责：

- Qt Widgets 主界面
- 站点编辑
- 日志、监控、备份展示
- 连接管理与部署交互

当前特点：

- 主窗口已经按多块流程连续拆分
- 但 `MainWindow` 仍是整体复杂度最高的类之一

### 5. `app`

职责：

- 应用启动入口
- Translator、主题与主窗口初始化

### 6. `tests`

职责：

- 单元测试
- 回归验证

当前状态：

- 已覆盖核心模型、备份、归档、监控历史、连接持久化、ClusterManager 等关键路径

---

## 核心对象

### 配置模型

- `ServerBlock`
- `LocationBlock`
- `UpstreamBlock`
- `SslConfig`
- `NginxConfig`

这些模型承担：

- 结构化表示 Nginx 配置
- 文本序列化
- 基础导入解析

### 控制器抽象

- `INginxController`
- `LocalNginxController`
- `RemoteNginxController`

当前设计价值：

- 让 UI 尽量通过统一接口驱动本地与远程流程
- 将差异控制在控制器层

### 主窗口

`MainWindow` 当前负责：

- 连接切换
- 配置加载
- 站点选择
- 保存与删除
- 归档导入导出
- Upstream 管理
- 日志、监控、备份刷新
- 部署流程入口

当前风险：

- 该类责任仍然偏多
- 已通过连续抽取辅助方法降低复杂度，但尚未完全收口

---

## 界面布局

当前采用典型的桌面管理工具布局：

- 左侧：站点 / Upstream 导航 + 连接管理
- 右侧：站点编辑器与多个标签页
- 顶部：菜单栏
- 底部：状态栏

右侧主要标签页：

- Basic
- Locations
- SSL
- Logs
- Monitor
- Backups

---

## 主题与资源

当前使用统一深色科技风主题，集中在 QSS 中管理：

- 颜色
- 圆角
- 边框
- 列表与表头样式

相关资源：

- [theme_dark.qss](F:/gongzuo/NginxTools/resources/styles/theme_dark.qss)
- [UI_SPEC.md](F:/gongzuo/NginxTools/docs/UI_SPEC.md)

---

## 远程功能设计现状

### 已实现

- 新增远程连接
- 连接切换与持久化
- 远程配置目录读取
- 远程站点保存
- 远程备份恢复
- 远程归档导入导出
- 批量部署
- 远程监控失败原因细化

### 尚未完全证明

- 真实目标主机上的端到端验证闭环

验证要求见：

- [REMOTE_VALIDATION.md](F:/gongzuo/NginxTools/docs/REMOTE_VALIDATION.md)

---

## 测试与审计

当前工程具备自动化回归能力，但“测试通过”不等于“全部完成”。

自动化测试可证明：

- 构建未损坏
- 核心逻辑未明显回归

仍需额外证明的内容：

- 真实远程环境中的可用性
- 关键 UI 流程的最终体验

完成度判断见：

- [COMPLETION_AUDIT.md](F:/gongzuo/NginxTools/docs/COMPLETION_AUDIT.md)
