<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN">
<context>
    <name>nxt::BackupPanel</name>
    <message>
        <source>Saved backup versions</source>
        <translation>已保存的备份版本</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>刷新</translation>
    </message>
    <message>
        <source>Restore Selected</source>
        <translation>恢复所选版本</translation>
    </message>
    <message>
        <source>Backups created for the selected site will appear here.</source>
        <translation>所选站点创建的备份将显示在这里。</translation>
    </message>
    <message>
        <source>%1 backup version(s) available for restore.</source>
        <translation>有 %1 个备份版本可供恢复。</translation>
    </message>
</context>
<context>
    <name>nxt::ClusterDeployDialog</name>
    <message>
        <source>Deploy Current Config</source>
        <translation>部署当前配置</translation>
    </message>
    <message>
        <source>Select target connections</source>
        <translation>选择目标连接</translation>
    </message>
    <message>
        <source>Select all targets</source>
        <translation>全选目标</translation>
    </message>
    <message>
        <source>Serialized config preview</source>
        <translation>序列化配置预览</translation>
    </message>
    <message>
        <source>Review the generated config, choose one or more targets, then deploy.</source>
        <translation>请先检查生成的配置，选择一个或多个目标，然后开始部署。</translation>
    </message>
    <message>
        <source>Deployment results</source>
        <translation>部署结果</translation>
    </message>
    <message>
        <source>Deploy</source>
        <translation>部署</translation>
    </message>
    <message>
        <source>Deployment is ready to start.</source>
        <translation>部署已准备就绪。</translation>
    </message>
    <message>
        <source>Deploy Again</source>
        <translation>再次部署</translation>
    </message>
    <message>
        <source>Deployment finished with one or more failures.</source>
        <translation>部署已完成，但有一个或多个目标失败。</translation>
    </message>
    <message>
        <source>Deployment finished successfully.</source>
        <translation>部署成功完成。</translation>
    </message>
</context>
<context>
    <name>nxt::ConnectionDialog</name>
    <message>
        <source>Add Remote Connection</source>
        <translation>添加远程连接</translation>
    </message>
    <message>
        <source>Auth method</source>
        <translation>认证方式</translation>
    </message>
    <message>
        <source>Public Key</source>
        <translation>公钥</translation>
    </message>
    <message>
        <source>Password</source>
        <translation>密码</translation>
    </message>
    <message>
        <source>Host</source>
        <translation>主机</translation>
    </message>
    <message>
        <source>Port</source>
        <translation>端口</translation>
    </message>
    <message>
        <source>Username</source>
        <translation>用户名</translation>
    </message>
    <message>
        <source>Private key path</source>
        <translation>私钥路径</translation>
    </message>
    <message>
        <source>Passphrase</source>
        <translation type="vanished">口令</translation>
    </message>
    <message>
        <source>This build currently runs remote commands through the system ssh/scp tools. Password authentication is not supported in that flow yet, so public key mode is recommended.</source>
        <translation>当前构建通过系统 ssh/scp 工具执行远程操作，这条链路暂不支持密码认证，建议使用公钥模式。</translation>
    </message>
    <message>
        <source>Public key authentication is the recommended mode for this build. Ensure the private key file exists on the local machine and the server accepts key-based login.</source>
        <translation>当前构建推荐使用公钥认证。请确认本地私钥文件存在，并且目标服务器允许使用密钥登录。</translation>
    </message>
</context>
<context>
    <name>nxt::ConnectionManagerWidget</name>
    <message>
        <source>Connections</source>
        <translation>连接列表</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Add Connection</source>
        <translation>添加连接</translation>
    </message>
    <message>
        <source>Remove Connection</source>
        <translation>移除连接</translation>
    </message>
</context>
<context>
    <name>nxt::LocationForm</name>
    <message>
        <source>Reverse Proxy</source>
        <translation>反向代理</translation>
    </message>
    <message>
        <source>Static File</source>
        <translation>静态文件</translation>
    </message>
    <message>
        <source>Redirect</source>
        <translation>重定向</translation>
    </message>
    <message>
        <source>Upstream Reference</source>
        <translation>Upstream 引用</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Match modifier</source>
        <translation>匹配修饰符</translation>
    </message>
    <message>
        <source>Path</source>
        <translation>路径</translation>
    </message>
    <message>
        <source>Enable websocket headers</source>
        <translation>启用 WebSocket 头</translation>
    </message>
    <message>
        <source>Connect timeout (s)</source>
        <translation>连接超时（秒）</translation>
    </message>
    <message>
        <source>Enable autoindex</source>
        <translation>启用目录索引</translation>
    </message>
    <message>
        <source>Return code</source>
        <translation>返回码</translation>
    </message>
    <message>
        <source>Target</source>
        <translation>目标地址</translation>
    </message>
    <message>
        <source>Upstream name</source>
        <translation>Upstream 名称</translation>
    </message>
    <message>
        <source>Custom directives</source>
        <translation>自定义指令</translation>
    </message>
    <message>
        <source>/api/</source>
        <translation>/api/</translation>
    </message>
    <message>
        <source>http://127.0.0.1:8080</source>
        <translation>http://127.0.0.1:8080</translation>
    </message>
    <message>
        <source>proxy_pass</source>
        <translation>proxy_pass</translation>
    </message>
    <message>
        <source>root</source>
        <translation>root</translation>
    </message>
    <message>
        <source>index</source>
        <translation>index</translation>
    </message>
</context>
<context>
    <name>nxt::LogViewer</name>
    <message>
        <source>Access and error log tail</source>
        <translation>访问与错误日志尾部</translation>
    </message>
    <message>
        <source>Filter keyword</source>
        <translation>筛选关键字</translation>
    </message>
    <message>
        <source>Auto refresh</source>
        <translation>自动刷新</translation>
    </message>
    <message>
        <source>Refresh Logs</source>
        <translation>刷新日志</translation>
    </message>
    <message>
        <source>Access Log</source>
        <translation>访问日志</translation>
    </message>
    <message>
        <source>Error Log</source>
        <translation>错误日志</translation>
    </message>
    <message>
        <source>Logs for the active connection will appear here.</source>
        <translation>活动连接的日志将显示在这里。</translation>
    </message>
    <message>
        <source>Showing both access and error logs for the active connection.</source>
        <translation>正在显示活动连接的访问日志和错误日志。</translation>
    </message>
    <message>
        <source>Showing available log output for the active connection.</source>
        <translation>正在显示活动连接的可用日志输出。</translation>
    </message>
    <message>
        <source>No log lines matched the filter keyword &quot;%1&quot;.</source>
        <translation>没有日志行匹配筛选关键字“%1”。</translation>
    </message>
    <message>
        <source>Filtered log output by keyword &quot;%1&quot;.</source>
        <translation>已按关键字“%1”筛选日志输出。</translation>
    </message>
</context>
<context>
    <name>nxt::MainWindow</name>
    <message>
        <source>&amp;File</source>
        <translation>文件(&amp;F)</translation>
    </message>
    <message>
        <source>Import Config Directory</source>
        <translation>导入配置目录</translation>
    </message>
    <message>
        <source>Import Config Archive</source>
        <translation>导入配置归档</translation>
    </message>
    <message>
        <source>Export Config Archive</source>
        <translation>导出配置归档</translation>
    </message>
    <message>
        <source>Exit</source>
        <translation>退出</translation>
    </message>
    <message>
        <source>&amp;View</source>
        <translation>视图(&amp;V)</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>刷新</translation>
    </message>
    <message>
        <source>&amp;Tools</source>
        <translation>工具(&amp;T)</translation>
    </message>
    <message>
        <source>Manage Upstreams</source>
        <translation>管理 Upstream</translation>
    </message>
    <message>
        <source>Deploy Current Config</source>
        <translation>部署当前配置</translation>
    </message>
    <message>
        <source>&amp;Language</source>
        <translation>语言(&amp;L)</translation>
    </message>
    <message>
        <source>Follow System</source>
        <translation>跟随系统</translation>
    </message>
    <message>
        <source>English</source>
        <translation>英文</translation>
    </message>
    <message>
        <source>Chinese (Simplified)</source>
        <translation>简体中文</translation>
    </message>
    <message>
        <source>&amp;Help</source>
        <translation>帮助(&amp;H)</translation>
    </message>
    <message>
        <source>About</source>
        <translation>关于</translation>
    </message>
    <message>
        <source>Local connection ready</source>
        <translation>本地连接已就绪</translation>
    </message>
    <message>
        <source>nginx version: pending detect</source>
        <translation>nginx 版本：等待检测</translation>
    </message>
    <message>
        <source>Monitor pending</source>
        <translation>监控等待中</translation>
    </message>
    <message>
        <source>Last action: none</source>
        <translation>最后操作：无</translation>
    </message>
    <message>
        <source>Monitor unavailable</source>
        <translation>监控不可用</translation>
    </message>
    <message>
        <source>Monitor polling unavailable: %1</source>
        <translation>监控轮询不可用：%1</translation>
    </message>
    <message>
        <source>%1 | %2</source>
        <translation>%1 | %2</translation>
    </message>
    <message>
        <source>nginx version: not detected</source>
        <translation>nginx 版本：未检测到</translation>
    </message>
    <message>
        <source>nginx version: %1</source>
        <translation>nginx 版本：%1</translation>
    </message>
    <message>
        <source>Unnamed Site</source>
        <translation>未命名站点</translation>
    </message>
    <message>
        <source>Unnamed upstream</source>
        <translation>未命名 upstream</translation>
    </message>
    <message>
        <source>No site configuration files were found in %1. Create a new site to get started.</source>
        <translation>在 %1 中没有找到站点配置文件。可以先创建一个新站点开始使用。</translation>
    </message>
    <message>
        <source>Unable to load remote configuration. %1</source>
        <translation>无法加载远程配置。%1</translation>
    </message>
    <message>
        <source>Loaded %1 site configuration(s) from %2</source>
        <translation>已从 %2 加载 %1 个站点配置</translation>
    </message>
    <message>
        <source>Select Nginx Config Directory</source>
        <translation>选择 Nginx 配置目录</translation>
    </message>
    <message>
        <source>No site config files were found in the selected directory.</source>
        <translation>所选目录中没有找到站点配置文件。</translation>
    </message>
    <message>
        <source>Failed to upload: %1</source>
        <translation>上传失败：%1</translation>
    </message>
    <message>
        <source>Imported %1 config file(s) into %2</source>
        <translation>已向 %2 导入 %1 个配置文件</translation>
    </message>
    <message>
        <source>Imported configs from %1 into %2</source>
        <translation>已从 %1 导入配置到 %2</translation>
    </message>
    <message>
        <source>Imported config directory into %1</source>
        <translation>已将配置目录导入到 %1</translation>
    </message>
    <message>
        <source>Imported %1 site configuration(s) from %2</source>
        <translation>已从 %2 导入 %1 个站点配置</translation>
    </message>
    <message>
        <source>Imported configs from %1</source>
        <translation>已从 %1 导入配置</translation>
    </message>
    <message>
        <source>Select Config Archive</source>
        <translation>选择配置归档</translation>
    </message>
    <message>
        <source>Zip Archives (*.zip)</source>
        <translation>Zip 归档 (*.zip)</translation>
    </message>
    <message>
        <source>Import Archive</source>
        <translation>导入归档</translation>
    </message>
    <message>
        <source>Failed to import archive:
%1</source>
        <translation>导入归档失败：
%1</translation>
    </message>
    <message>
        <source>Imported archive into %1</source>
        <translation>已将归档导入到 %1</translation>
    </message>
    <message>
        <source>Imported config archive into %1</source>
        <translation>已将配置归档导入到 %1</translation>
    </message>
    <message>
        <source>Export Archive</source>
        <translation>导出归档</translation>
    </message>
    <message>
        <source>Failed to export archive:
%1</source>
        <translation>导出归档失败：
%1</translation>
    </message>
    <message>
        <source>Exported config archive to %1</source>
        <translation>已将配置归档导出到 %1</translation>
    </message>
    <message>
        <source>Exported archive to %1</source>
        <translation>已导出归档到 %1</translation>
    </message>
    <message>
        <source>Exported config archive from %1</source>
        <translation>已从 %1 导出配置归档</translation>
    </message>
    <message>
        <source>Upstreams</source>
        <translation>Upstream</translation>
    </message>
    <message>
        <source>Failed to save upstreams: %1</source>
        <translation>保存 upstream 失败：%1</translation>
    </message>
    <message>
        <source>Saved %1 upstream configuration(s)</source>
        <translation>已保存 %1 个 upstream 配置</translation>
    </message>
    <message>
        <source>Remote Connection</source>
        <translation>远程连接</translation>
    </message>
    <message>
        <source>Host and username are required.</source>
        <translation>主机和用户名不能为空。</translation>
    </message>
    <message>
        <source>Failed to add remote connection %1.

%2</source>
        <translation>添加远程连接 %1 失败。

%2</translation>
    </message>
    <message>
        <source>The connection was added, but saving it to local settings failed.</source>
        <translation>连接已添加，但保存到本地设置失败。</translation>
    </message>
    <message>
        <source>Added remote connection %1</source>
        <translation>已添加远程连接 %1</translation>
    </message>
    <message>
        <source>Remove Connection</source>
        <translation>移除连接</translation>
    </message>
    <message>
        <source>The local machine connection cannot be removed.</source>
        <translation>本地机器连接不能被移除。</translation>
    </message>
    <message>
        <source>Remove connection %1 from the list?</source>
        <translation>要从列表中移除连接 %1 吗？</translation>
    </message>
    <message>
        <source>Removed connection %1</source>
        <translation>已移除连接 %1</translation>
    </message>
    <message>
        <source>new-site-%1</source>
        <translation>new-site-%1</translation>
    </message>
    <message>
        <source>Created a new draft site. Update fields and save when ready.</source>
        <translation>已创建新的草稿站点。请完善字段后保存。</translation>
    </message>
    <message>
        <source>Created draft site %1</source>
        <translation>已创建草稿站点 %1</translation>
    </message>
    <message>
        <source>Delete Site</source>
        <translation>删除站点</translation>
    </message>
    <message>
        <source>Delete site %1 and remove its config file?</source>
        <translation>删除站点 %1 并移除其配置文件吗？</translation>
    </message>
    <message>
        <source>Failed to remove config file:
%1</source>
        <translation>移除配置文件失败：
%1</translation>
    </message>
    <message>
        <source>Deleted site %1</source>
        <translation>已删除站点 %1</translation>
    </message>
    <message>
        <source>There are unsaved changes for this site.</source>
        <translation>当前站点有未保存的更改。</translation>
    </message>
    <message>
        <source>Site name is required before saving.</source>
        <translation>保存前必须填写站点名称。</translation>
    </message>
    <message>
        <source>Failed to save the site config to %1</source>
        <translation>保存站点配置到 %1 失败</translation>
    </message>
    <message>
        <source>Saved site config to %1</source>
        <translation>已将站点配置保存到 %1</translation>
    </message>
    <message>
        <source>Saved site config to %1 and created backup %2</source>
        <translation>已将站点配置保存到 %1，并创建备份 %2</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <translation>已保存 %1</translation>
    </message>
    <message>
        <source>Saved site %1</source>
        <translation>已保存站点 %1</translation>
    </message>
    <message>
        <source>Start</source>
        <translation>启动</translation>
    </message>
    <message>
        <source>Failed to start nginx on the active connection.</source>
        <translation>在当前活动连接上启动 nginx 失败。</translation>
    </message>
    <message>
        <source>Start command failed.</source>
        <translation>启动命令失败。</translation>
    </message>
    <message>
        <source>Started nginx on %1</source>
        <translation>已在 %1 上启动 nginx</translation>
    </message>
    <message>
        <source>Start command dispatched successfully.</source>
        <translation>启动命令已成功发出。</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Failed to stop nginx on the active connection.</source>
        <translation>在当前活动连接上停止 nginx 失败。</translation>
    </message>
    <message>
        <source>Stop command failed.</source>
        <translation>停止命令失败。</translation>
    </message>
    <message>
        <source>Stopped nginx on %1</source>
        <translation>已在 %1 上停止 nginx</translation>
    </message>
    <message>
        <source>Stop command dispatched successfully.</source>
        <translation>停止命令已成功发出。</translation>
    </message>
    <message>
        <source>Restart</source>
        <translation>重启</translation>
    </message>
    <message>
        <source>Failed to restart nginx on the active connection.</source>
        <translation>在当前活动连接上重启 nginx 失败。</translation>
    </message>
    <message>
        <source>Restart command failed.</source>
        <translation>重启命令失败。</translation>
    </message>
    <message>
        <source>Restarted nginx on %1</source>
        <translation>已在 %1 上重启 nginx</translation>
    </message>
    <message>
        <source>Restart command dispatched successfully.</source>
        <translation>重启命令已成功发出。</translation>
    </message>
    <message>
        <source>Config test result: %1</source>
        <translation>配置测试结果：%1</translation>
    </message>
    <message>
        <source>nginx -t</source>
        <translation>nginx -t</translation>
    </message>
    <message>
        <source>No output returned.</source>
        <translation>没有返回输出。</translation>
    </message>
    <message>
        <source>Validated nginx configuration</source>
        <translation>已校验 nginx 配置</translation>
    </message>
    <message>
        <source>nginx -t reported an error</source>
        <translation>nginx -t 报告了错误</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>重新加载</translation>
    </message>
    <message>
        <source>Reload command reported a failure.</source>
        <translation>重新加载命令报告失败。</translation>
    </message>
    <message>
        <source>nginx reload failed. Check nginx path and permissions.</source>
        <translation>nginx reload 失败。请检查 nginx 路径和权限。</translation>
    </message>
    <message>
        <source>Reload command dispatched successfully.</source>
        <translation>重新加载命令已成功发出。</translation>
    </message>
    <message>
        <source>Reloaded nginx</source>
        <translation>已重新加载 nginx</translation>
    </message>
    <message>
        <source>Reloaded nginx on %1</source>
        <translation>已在 %1 上重新加载 nginx</translation>
    </message>
    <message>
        <source>No logs available yet. Check nginx paths, permissions, or runtime status.</source>
        <translation>暂时没有可用日志。请检查 nginx 路径、权限或运行状态。</translation>
    </message>
    <message>
        <source>Monitor database is not available.</source>
        <translation>监控数据库不可用。</translation>
    </message>
    <message>
        <source>No monitor history recorded in the last hour.</source>
        <translation>最近一小时内没有监控历史记录。</translation>
    </message>
    <message>
        <source>Remote monitor unavailable</source>
        <translation>远程监控不可用</translation>
    </message>
    <message>
        <source>Remote stub_status is unavailable.
%1</source>
        <translation>远程 stub_status 不可用。
%1</translation>
    </message>
    <message>
        <source>Select a saved site to inspect backups.</source>
        <translation>请选择一个已保存的站点来查看备份。</translation>
    </message>
    <message>
        <source>No backups have been created for this site yet.</source>
        <translation>当前站点还没有创建备份。</translation>
    </message>
    <message>
        <source>Restore Backup</source>
        <translation>恢复备份</translation>
    </message>
    <message>
        <source>Failed to restore backup:
%1</source>
        <translation>恢复备份失败：
%1</translation>
    </message>
    <message>
        <source>Restored backup %1</source>
        <translation>已恢复备份 %1</translation>
    </message>
    <message>
        <source>Failed to stage remote file %1 for export.</source>
        <translation>为导出暂存远程文件 %1 失败。</translation>
    </message>
    <message>
        <source>Failed to read staged config file %1.</source>
        <translation>读取暂存配置文件 %1 失败。</translation>
    </message>
    <message>
        <source>Failed to upload config file %1 to the remote server.</source>
        <translation>上传配置文件 %1 到远程服务器失败。</translation>
    </message>
    <message>
        <source>Active: %1 | Requests: %2 | QPS: %3</source>
        <translation>活动连接：%1 | 请求数：%2 | QPS：%3</translation>
    </message>
    <message>
        <source>About %1</source>
        <translation>关于 %1</translation>
    </message>
    <message>
        <source>%1

A Qt-based desktop tool for editing, testing, monitoring, backing up, and deploying Nginx configuration.

Current build highlights:
- Local and remote connection management
- Site, location, SSL, log, monitor, and backup panels
- Config archive import/export and batch deployment</source>
        <translation>%1

一个基于 Qt 的桌面工具，用于编辑、测试、监控、备份和部署 Nginx 配置。

当前版本重点能力：
- 本地与远程连接管理
- 站点、Location、SSL、日志、监控和备份面板
- 配置归档导入导出与批量部署</translation>
    </message>
    <message>
        <source>Language Preference</source>
        <translation>语言偏好</translation>
    </message>
    <message>
        <source>The language preference has been saved. Restart the application to apply it if the matching translation files are available.</source>
        <translation>语言偏好已保存。如果对应翻译文件可用，重启应用后即可生效。</translation>
    </message>
    <message>
        <source>Last action: %1 (%2)</source>
        <translation>最后操作：%1（%2）</translation>
    </message>
    <message>
        <source>NGINX CONTROL</source>
        <translation>NGINX 控制台</translation>
    </message>
    <message>
        <source>Nginx Config Studio</source>
        <translation>Nginx 配置工作台</translation>
    </message>
    <message>
        <source>Unified local and remote Nginx editing, validation, monitoring, backup, and deployment.</source>
        <translation>统一管理本地与远程 Nginx 的编辑、验证、监控、备份和部署。</translation>
    </message>
    <message>
        <source>Active Connection</source>
        <translation>活动连接</translation>
    </message>
    <message>
        <source>Runtime Version</source>
        <translation>运行时版本</translation>
    </message>
    <message>
        <source>Monitor Stream</source>
        <translation>监控数据流</translation>
    </message>
    <message>
        <source>Last Action</source>
        <translation>最近操作</translation>
    </message>
    <message>
        <source>WORKSPACE</source>
        <translation>工作区</translation>
    </message>
    <message>
        <source>Sites, clusters, and rollout targets</source>
        <translation>站点、集群与发布目标</translation>
    </message>
    <message>
        <source>Use the left rail to switch environments, choose site configs, and manage upstream groups.</source>
        <translation>使用左侧栏切换环境、选择站点配置并管理 Upstream 分组。</translation>
    </message>
    <message>
        <source>Welcome</source>
        <translation>欢迎</translation>
    </message>
    <message>
        <source>Workspace</source>
        <translation>工作区</translation>
    </message>
    <message>
        <source>Local</source>
        <translation>本地</translation>
    </message>
    <message>
        <source>Pending detect</source>
        <translation>等待检测</translation>
    </message>
    <message>
        <source>Awaiting metrics</source>
        <translation>等待指标</translation>
    </message>
    <message>
        <source>No actions yet</source>
        <translation>暂无操作</translation>
    </message>
    <message>
        <source>Add at least one additional connection before deploying.</source>
        <translation>部署前请至少添加一个其他连接。</translation>
    </message>
    <message>
        <source>Select at least one target connection before deploying.</source>
        <translation>部署前请至少选择一个目标连接。</translation>
    </message>
    <message>
        <source>The selected target list is empty.</source>
        <translation>所选目标列表为空。</translation>
    </message>
    <message>
        <source>Deploying config to %1 target(s)...</source>
        <translation>正在向 %1 个目标部署配置...</translation>
    </message>
    <message>
        <source>Deployment finished.</source>
        <translation>部署已完成。</translation>
    </message>
    <message>
        <source>
Succeeded: %1</source>
        <translation>
成功：%1</translation>
    </message>
    <message>
        <source>
Failed: %1</source>
        <translation>
失败：%1</translation>
    </message>
    <message>
        <source>Deployment finished for %1 target(s)</source>
        <translation>已完成 %1 个目标的部署</translation>
    </message>
    <message>
        <source>The site name is not a safe configuration file name. Rename it before deleting.</source>
        <translation>站点名称不是安全的配置文件名，请重命名后再删除。</translation>
    </message>
    <message>
        <source>Site name must start with a letter or number and may only contain letters, numbers, dots, underscores, and hyphens.</source>
        <translation>站点名称必须以字母或数字开头，并且只能包含字母、数字、点、下划线和连字符。</translation>
    </message>
    <message>
        <source>Access and error logs loaded from %1.</source>
        <translation>已从 %1 加载访问日志和错误日志。</translation>
    </message>
    <message>
        <source>Partial log output loaded from %1.</source>
        <translation>已从 %1 加载部分日志输出。</translation>
    </message>
    <message>
        <source>%1 backup version(s) available for the selected site.</source>
        <translation>所选站点有 %1 个可用备份版本。</translation>
    </message>
    <message>
        <source>%1 active / %2 qps</source>
        <translation>%1 个活动连接 / %2 QPS</translation>
    </message>
    <message>
        <source>Rename Site</source>
        <translation>重命名站点</translation>
    </message>
    <message>
        <source>The site was saved with its new name, but the previous config file could not be removed:
%1</source>
        <translation>站点已使用新名称保存，但无法删除之前的配置文件：
%1</translation>
    </message>
</context>
<context>
    <name>nxt::MonitorChart</name>
    <message>
        <source>No monitor history yet.</source>
        <translation>暂时没有监控历史。</translation>
    </message>
    <message>
        <source>Requests</source>
        <translation>请求数</translation>
    </message>
    <message>
        <source>Active Connections</source>
        <translation>活动连接</translation>
    </message>
</context>
<context>
    <name>nxt::NginxUtils</name>
    <message>
        <source>Remote stub_status returned no data. Ensure nginx exposes %1 and curl or wget is available on the target host.</source>
        <translation type="vanished">远程 stub_status 没有返回数据。请确认 nginx 已暴露 %1，并且目标主机安装了 curl 或 wget。</translation>
    </message>
    <message>
        <source>The remote SSH session is not connected. Reconnect to the target host and try refreshing the monitor again.</source>
        <translation type="vanished">远程 SSH 会话未连接。请重新连接目标主机后再刷新监控。</translation>
    </message>
    <message>
        <source>Remote stub_status could not be fetched because neither curl nor wget is available on the target host.</source>
        <translation type="vanished">无法获取远程 stub_status，因为目标主机上既没有 curl 也没有 wget。</translation>
    </message>
    <message>
        <source>The remote stub_status endpoint %1 refused the connection. Ensure nginx is running and exposes the status location.</source>
        <translation type="vanished">远程 stub_status 端点 %1 拒绝了连接。请确认 nginx 正在运行，并且已暴露该状态地址。</translation>
    </message>
    <message>
        <source>The remote stub_status endpoint %1 was not found. Ensure the status location is configured on the target host.</source>
        <translation type="vanished">未找到远程 stub_status 端点 %1。请确认目标主机已配置该状态地址。</translation>
    </message>
    <message>
        <source>Remote stub_status returned unexpected output.</source>
        <translation type="vanished">远程 stub_status 返回了无法识别的输出。</translation>
    </message>
    <message>
        <source>Remote stub_status returned unexpected output: %1</source>
        <translation type="vanished">远程 stub_status 返回了无法识别的输出：%1</translation>
    </message>
</context>
<context>
    <name>nxt::SiteFormWidget</name>
    <message>
        <source>Site Editor</source>
        <translation>站点编辑器</translation>
    </message>
    <message>
        <source>Select a site to start editing.</source>
        <translation>请选择一个站点开始编辑。</translation>
    </message>
    <message>
        <source>Basic</source>
        <translation>基础</translation>
    </message>
    <message>
        <source>Locations</source>
        <translation>Locations</translation>
    </message>
    <message>
        <source>SSL</source>
        <translation>SSL</translation>
    </message>
    <message>
        <source>Logs</source>
        <translation>日志</translation>
    </message>
    <message>
        <source>Monitor</source>
        <translation>监控</translation>
    </message>
    <message>
        <source>Backups</source>
        <translation>备份</translation>
    </message>
    <message>
        <source>Test Config</source>
        <translation>测试配置</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <source>Server Basics</source>
        <translation>服务器基础信息</translation>
    </message>
    <message>
        <source>Site name</source>
        <translation>站点名称</translation>
    </message>
    <message>
        <source>Server names</source>
        <translation>服务域名</translation>
    </message>
    <message>
        <source>Listen port</source>
        <translation>监听端口</translation>
    </message>
    <message>
        <source>Advanced directives</source>
        <translation>高级指令</translation>
    </message>
    <message>
        <source>Add Location</source>
        <translation>添加 Location</translation>
    </message>
    <message>
        <source>Recent stub_status history</source>
        <translation>最近的 stub_status 历史</translation>
    </message>
    <message>
        <source>Refresh Monitor</source>
        <translation>刷新监控</translation>
    </message>
    <message>
        <source>New Site</source>
        <translation>新站点</translation>
    </message>
    <message>
        <source>Editing site configuration.</source>
        <translation>正在编辑站点配置。</translation>
    </message>
    <message>
        <source>Proxy</source>
        <translation>代理</translation>
    </message>
    <message>
        <source>Static</source>
        <translation>静态</translation>
    </message>
    <message>
        <source>Redirect</source>
        <translation>重定向</translation>
    </message>
    <message>
        <source>Upstream</source>
        <translation>Upstream</translation>
    </message>
    <message>
        <source>Start</source>
        <translation>启动</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Restart</source>
        <translation>重启</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>重新加载</translation>
    </message>
    <message>
        <source>example.com, www.example.com</source>
        <translation>example.com, www.example.com</translation>
    </message>
    <message>
        <source>One nginx directive per line</source>
        <translation>每行一条 Nginx 指令</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
</context>
<context>
    <name>nxt::SiteListModel</name>
    <message>
        <source>Sites</source>
        <translation>站点</translation>
    </message>
    <message>
        <source>Upstreams</source>
        <translation>Upstream</translation>
    </message>
</context>
<context>
    <name>nxt::SiteListWidget</name>
    <message>
        <source>Sites &amp; Upstreams</source>
        <translation>站点与 Upstream</translation>
    </message>
    <message>
        <source>New</source>
        <translation>新建</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <source>New Site</source>
        <translation>新建站点</translation>
    </message>
    <message>
        <source>Delete Site</source>
        <translation>删除站点</translation>
    </message>
    <message>
        <source>Manage Upstreams</source>
        <translation>管理 Upstream</translation>
    </message>
</context>
<context>
    <name>nxt::SslForm</name>
    <message>
        <source>Enable SSL for this site</source>
        <translation>为此站点启用 SSL</translation>
    </message>
    <message>
        <source>Certificate path</source>
        <translation>证书路径</translation>
    </message>
    <message>
        <source>Private key path</source>
        <translation>私钥路径</translation>
    </message>
    <message>
        <source>Protocols</source>
        <translation>协议</translation>
    </message>
    <message>
        <source>Ciphers</source>
        <translation>加密套件</translation>
    </message>
    <message>
        <source>Generate Self-Signed</source>
        <translation>生成自签名证书</translation>
    </message>
    <message>
        <source>Configure certificate files or generate a self-signed pair.</source>
        <translation>请配置证书文件，或生成一对自签名证书。</translation>
    </message>
    <message>
        <source>Failed to generate self-signed certificate. Ensure OpenSSL is installed and on PATH.</source>
        <translation>生成自签名证书失败。请确认已安装 OpenSSL 并已加入 PATH。</translation>
    </message>
    <message>
        <source>Generated self-signed certificate at %1</source>
        <translation>已在 %1 生成自签名证书</translation>
    </message>
    <message>
        <source>TLSv1.2 TLSv1.3</source>
        <translation>TLSv1.2 TLSv1.3</translation>
    </message>
    <message>
        <source>HIGH:!aNULL:!MD5</source>
        <translation>HIGH:!aNULL:!MD5</translation>
    </message>
</context>
<context>
    <name>nxt::UpstreamDialog</name>
    <message>
        <source>Manage Upstreams</source>
        <translation>管理 Upstream</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Save Upstreams</source>
        <translation>保存 Upstream</translation>
    </message>
    <message>
        <source>Unnamed upstream</source>
        <translation>未命名 upstream</translation>
    </message>
    <message>
        <source>upstream_%1</source>
        <translation>upstream_%1</translation>
    </message>
</context>
<context>
    <name>nxt::UpstreamForm</name>
    <message>
        <source>Upstream name</source>
        <translation>Upstream 名称</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <translation>算法</translation>
    </message>
    <message>
        <source>Servers (one per line: address weight max_fails fail_timeout state)</source>
        <translation>服务器列表（每行一个：address weight max_fails fail_timeout state）</translation>
    </message>
    <message>
        <source>10.0.0.1:8080 1 1 10 active</source>
        <translation>10.0.0.1:8080 1 1 10 active</translation>
    </message>
</context>
<context>
    <name>nxt::WelcomeWidget</name>
    <message>
        <source>NGINX CONTROL / DESKTOP</source>
        <translation>NGINX 控制台 / 桌面端</translation>
    </message>
    <message>
        <source>CONFIGURE / VALIDATE / OBSERVE / DEPLOY</source>
        <translation>配置 / 验证 / 观测 / 部署</translation>
    </message>
    <message>
        <source>Nginx operations,
without the command-line fog.</source>
        <translation>Nginx 运维，
告别繁杂的命令行。</translation>
    </message>
    <message>
        <source>Manage local and remote Nginx environments from one focused control surface. Every important action stays visible, testable, and reversible.</source>
        <translation>通过统一控制界面管理本地与远程 Nginx 环境，让每项重要操作都清晰可见、可验证、可恢复。</translation>
    </message>
    <message>
        <source>Enter Workspace</source>
        <translation>进入工作区</translation>
    </message>
    <message>
        <source>Add Remote</source>
        <translation>添加远程连接</translation>
    </message>
    <message>
        <source>Import Config</source>
        <translation>导入配置</translation>
    </message>
    <message>
        <source>SYSTEM POSTURE</source>
        <translation>系统状态</translation>
    </message>
    <message>
        <source>Ready for control</source>
        <translation>控制台已就绪</translation>
    </message>
    <message>
        <source>Local runtime discovery</source>
        <translation>本地运行时检测</translation>
    </message>
    <message>
        <source>SSH remote management</source>
        <translation>SSH 远程管理</translation>
    </message>
    <message>
        <source>Qt runtime bundled</source>
        <translation>已内置 Qt 运行库</translation>
    </message>
    <message>
        <source>Configuration Studio</source>
        <translation>配置工作台</translation>
    </message>
    <message>
        <source>Edit server blocks, locations, upstreams, and TLS settings.</source>
        <translation>编辑 Server、Location、Upstream 和 TLS 设置。</translation>
    </message>
    <message>
        <source>Safe Operations</source>
        <translation>安全操作</translation>
    </message>
    <message>
        <source>Test configuration before reload and keep recoverable backups.</source>
        <translation>重载前验证配置，并保留可恢复的备份。</translation>
    </message>
    <message>
        <source>Live Observability</source>
        <translation>实时可观测</translation>
    </message>
    <message>
        <source>Inspect runtime status, traffic history, and operational logs.</source>
        <translation>查看运行状态、流量历史和操作日志。</translation>
    </message>
    <message>
        <source>Remote Rollout</source>
        <translation>远程发布</translation>
    </message>
    <message>
        <source>Connect over SSH and deploy to selected Nginx targets.</source>
        <translation>通过 SSH 连接并部署到所选 Nginx 目标。</translation>
    </message>
    <message>
        <source>DESKTOP RELEASE</source>
        <translation>桌面发布版</translation>
    </message>
</context>
</TS>
