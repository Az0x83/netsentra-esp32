#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"

# First run only: virtual environment
if [ ! -x .venv/bin/python ]; then python3 -m venv .venv; fi
.venv/bin/python -m pip install -r server/requirements.txt

# First run only: each user gets their own API key
if [ ! -f server/config.py ]; then
    key=$(.venv/bin/python -c "import secrets; print(secrets.token_hex(16))")
    echo "API_KEY = '$key'" > server/config.py
    echo "Copy this key into include/secrets.h : $key"
fi

.venv/bin/python server/app.py
