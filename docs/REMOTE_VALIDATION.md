# Remote Validation Guide

This document defines the manual validation flow for the remote SSH-based features in the current build.

## Goal

Prove that the current shell-based remote workflow is usable in a realistic environment, and capture evidence for the remaining completion audit.

## Preconditions

1. A reachable Linux host with nginx installed.
2. OpenSSH server enabled on the target host.
3. Public key login configured for the target user.
4. The target host exposes an nginx config directory such as `/etc/nginx/conf.d`.
5. `curl` or `wget` is installed on the target host if remote monitor validation is required.
6. Local machine has `ssh` and `scp` on `PATH`.

## Suggested Target Preparation

Run these commands on the target host before testing:

```bash
sudo mkdir -p /etc/nginx/conf.d
sudo touch /etc/nginx/conf.d/codex-remote-check.conf
sudo nginx -t
```

If remote monitor validation is needed, ensure a `stub_status` location exists:

```nginx
location /nginx_status {
    stub_status;
    allow 127.0.0.1;
    deny all;
}
```

Reload nginx after editing:

```bash
sudo nginx -t && sudo nginx -s reload
```

## Validation Flow

### 1. Add a Remote Connection

1. Open the app.
2. Click `Add` in the connection panel.
3. Select `Public Key`.
4. Enter host, port, username, and key path.
5. Confirm the connection appears in the left panel.

Expected result:

- The connection is added successfully.
- The status bar switches to the selected remote connection.
- No password-based flow is accepted in the current build.

Evidence to capture:

- Screenshot of the connection list after adding the target.
- If it fails, the exact error dialog text.

### 2. Remote Config Load

1. Switch to the remote connection.
2. Wait for the main view to reload.

Expected result:

- Existing remote `.conf` files appear as sites and upstreams.
- If the remote directory is empty, the UI shows the explicit empty-state message.
- If the remote connection fails, the UI shows the explicit failure reason rather than creating a fake default site.

Evidence to capture:

- Screenshot of loaded remote sites, or the empty/failure state.

### 3. Save a Remote Site

1. Create or edit a site.
2. Click `Save`.
3. Confirm the file appears on the target host.

Target host verification:

```bash
ls -1 /etc/nginx/conf.d
cat /etc/nginx/conf.d/<site>.conf
```

Expected result:

- The site config is uploaded.
- Repeated saves create `.bak.<timestamp>` backups.

Evidence to capture:

- Target host command output showing the saved file.
- Target host command output showing at least one backup file after a repeated save.

### 4. Remote Logs and Backups

1. Open the `Logs` tab and click `Refresh Logs`.
2. Open the `Backups` tab and click `Refresh`.

Expected result:

- Logs show real content or an explicit connection/path error.
- Backups show created backup files or an explicit empty state.
- Disconnected remote sessions must not degrade into a generic "no data" state.

Evidence to capture:

- Screenshot of the logs tab.
- Screenshot of the backups tab.

### 5. Remote Config Test and Reload

1. Click `Test Config`.
2. Click `Reload`.

Expected result:

- `Test Config` shows remote `nginx -t` output.
- `Reload` reports success or a clear failure.

Evidence to capture:

- Screenshot of the result dialog for `nginx -t`.
- Screenshot of success or failure feedback after reload.

### 6. Remote Monitor

1. Open the `Monitor` tab.
2. Click `Refresh Monitor`.

Expected result:

- If `stub_status` is available, the chart updates and the status bar shows active connections, requests, and QPS.
- If `stub_status` is unavailable, the UI explains whether the issue is:
  - no output
  - SSH disconnected
  - `curl` and `wget` missing
  - connection refused
  - endpoint not found
  - unexpected output

Evidence to capture:

- Screenshot of the monitor chart if successful.
- Screenshot of the detailed remote monitor error if unsuccessful.

### 7. Remote Archive Import/Export

1. Export a config archive from the remote connection.
2. Remove or rename one remote config file on the host.
3. Import the archive back into the same remote connection.

Expected result:

- Export generates a local `.zip`.
- Import uploads staged `.conf` files back to the target host.

Evidence to capture:

- Local archive file path.
- Target host file listing before and after import.

### 8. Batch Deployment

1. Add at least one additional connection.
2. Use `Tools -> Deploy Current Config`.
3. Select one or more target connections.
4. Run deployment.

Expected result:

- Preview displays serialized config.
- Deployment results list successes and failures per target.
- If a reload fails after a successful config test, the dialog reports that failure explicitly.

Evidence to capture:

- Screenshot of the preview.
- Screenshot of the deployment results pane.

## Failure Cases Worth Recording

Record the exact UI text for these scenarios if encountered:

1. Missing local `ssh`.
2. Missing local `scp`.
3. Password mode selected.
4. Missing private key file.
5. Remote `curl` and `wget` both missing.
6. Remote `stub_status` connection refused.
7. Remote `stub_status` returns `404`.
8. Remote config directory empty.
9. Remote connection drops after being added.

## Completion Evidence Checklist

The remote workflow should only be considered fully verified when all of the following exist:

1. At least one successful public-key connection run.
2. At least one successful remote site save.
3. At least one successful remote config test and reload.
4. At least one successful remote archive export or import.
5. At least one successful deployment to another target.
6. At least one remote monitor success or one captured detailed monitor failure.
7. Screenshots or command output proving each step above.

## Evidence Recording

Use the companion template below to record each run and attach screenshots or command output:

- `docs/REMOTE_VALIDATION_RECORD_TEMPLATE.md`
