# Fordítás és feltöltés WiFi-n:  .\ota.ps1  [-Ip cím]
param([string]$Ip = "192.168.1.193")
$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot
$cli = "$env:LOCALAPPDATA\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
if (-not (Test-Path $cli)) { $cli = "$env:ProgramFiles\Arduino CLI\arduino-cli.exe" }   # önálló arduino-cli
$py = (Get-ChildItem "$env:LOCALAPPDATA\Programs\Python\Python3*\python.exe" -ErrorAction SilentlyContinue | Select-Object -First 1).FullName
if (-not $py) { $py = "python" }
$pw = [regex]::Match((Get-Content secrets.h -Raw), 'otaPassword = "([^"]*)"').Groups[1].Value
& $cli compile -b "esp8266:esp8266:generic:eesz=1M,FlashMode=dout,FlashFreq=40" --output-dir build .
if ($LASTEXITCODE) { exit 1 }
$espota = "$env:LOCALAPPDATA\Arduino15\packages\esp8266\hardware\esp8266\3.1.2\tools\espota.py"
foreach ($n in 1..4) {   # az elso UDP-csomag WiFi-n elveszhet
  & $py $espota -i $Ip -p 8266 -P 8267 "--auth=$pw" -f build\Temptransmitter.ino.bin
  if ($LASTEXITCODE -eq 0) { "Kesz."; exit 0 }
  Start-Sleep 2
}
exit 1
