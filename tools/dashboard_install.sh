#!/bin/sh
# Install the dashboard's systemd units on this machine (run as root):
#   nu-dashboard-http.service  serves $DIR/site on the Tailscale address, port 8000
#   nu-dashboard.path          watches build/GNOE78/report.json (written at the end
#                              of every ninja run) and starts...
#   nu-dashboard.service       ...tools/dashboard.py, which rebuilds the page
# Re-run after moving the repo. Remove: systemctl disable --now nu-dashboard-http
# nu-dashboard.path; rm /etc/systemd/system/nu-dashboard*.
set -e
REPO=$(cd "$(dirname "$0")/.." && pwd)
DIR=${NU_DASHBOARD_DIR:-/root/projects/nu-dashboard}
ADDR=${NU_DASHBOARD_ADDR:-$(tailscale ip -4 | head -1)}
PORT=${NU_DASHBOARD_PORT:-8000}
mkdir -p "$DIR/site"

cat > /etc/systemd/system/nu-dashboard-http.service <<EOF
[Unit]
Description=Nicktoons Unite decomp dashboard (static files on Tailscale)
After=network-online.target tailscaled.service
Wants=network-online.target

[Service]
ExecStart=/usr/bin/python3 -m http.server $PORT --bind $ADDR --directory $DIR/site
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
EOF

cat > /etc/systemd/system/nu-dashboard.service <<EOF
[Unit]
Description=Rebuild the Nicktoons Unite decomp dashboard
# Batch tools run many builds in a row; with systemd's default start limit
# (5 starts in 10 s) the watcher gives up for good. A rebuild takes ~1 s.
StartLimitIntervalSec=0

[Service]
Type=oneshot
Environment=HOME=/root NU_DASHBOARD_DIR=$DIR
WorkingDirectory=$REPO
Nice=19
ExecStart=/usr/bin/python3 $REPO/tools/dashboard.py
EOF

cat > /etc/systemd/system/nu-dashboard.path <<EOF
[Unit]
Description=Rebuild the dashboard after each build

[Path]
PathChanged=$REPO/build/GNOE78/report.json
Unit=nu-dashboard.service

[Install]
WantedBy=multi-user.target
EOF

systemctl daemon-reload
systemctl enable --now nu-dashboard-http.service nu-dashboard.path
systemctl start nu-dashboard.service
echo "dashboard: http://$ADDR:$PORT/"
