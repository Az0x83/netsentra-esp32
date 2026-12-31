Set-Location $PSScriptRoot

# First run only: virtual environment
if (-not (Test-Path .venv)) { py -m venv .venv }
.\.venv\Scripts\python -m pip install -r server\requirements.txt

# First run only: each user gets their own API key
if (-not (Test-Path server\config.py)) {
    $key = .\.venv\Scripts\python -c "import secrets; print(secrets.token_hex(16))"
    Set-Content server\config.py "API_KEY = '$key'"
    Write-Host "Copy this key into include\secrets.h : $key"
}

.\.venv\Scripts\python server\app.py
