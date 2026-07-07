# Remote Validation Record Template

Use this file as a copyable checklist when running the live SSH validation flow from `docs/REMOTE_VALIDATION.md`.

## Run Metadata

- Date:
- Operator:
- App build log:
- App test log:
- Local machine:
- Target host(s):
- SSH auth method:
- nginx version on target:

## 1. Add a Remote Connection

- Result:
- Evidence:
- Notes:

## 2. Remote Config Load

- Result:
- Evidence:
- Notes:

## 3. Save a Remote Site

- Result:
- Evidence:
- Notes:

## 4. Remote Logs and Backups

- Result:
- Evidence:
- Notes:

## 5. Remote Config Test and Reload

- Result:
- Evidence:
- Notes:

## 6. Remote Monitor

- Result:
- Evidence:
- Notes:

## 7. Remote Archive Import/Export

- Result:
- Evidence:
- Notes:

## 8. Batch Deployment

- Result:
- Evidence:
- Notes:

## Failure Cases Captured

- Missing local `ssh`:
- Missing local `scp`:
- Password mode selected:
- Missing private key file:
- Remote `curl` and `wget` both missing:
- Remote `stub_status` connection refused:
- Remote `stub_status` returns `404`:
- Remote config directory empty:
- Remote connection drops after being added:

## Final Assessment

- Successful public-key connection proven:
- Remote save with visible backup proven:
- Remote `nginx -t` proven:
- Remote reload proven:
- Remote archive import/export proven:
- Batch deployment proven:
- Remote monitor success or detailed failure proven:
- Remaining gaps:
