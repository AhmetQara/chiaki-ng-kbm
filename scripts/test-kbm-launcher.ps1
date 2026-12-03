# SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
param([string]$OutputDirectory = (Join-Path ([IO.Path]::GetTempPath()) ('chiaki-kbm-test-' + [guid]::NewGuid())))
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null
$reg = 'Software\Chiaki\KbmTests-' + [guid]::NewGuid()
$source = [IO.File]::ReadAllText((Join-Path $root 'kbm-launcher\Launcher.cs'))
if (!$source.Contains('Software\Chiaki\Chiaki')) { throw 'Launcher registry root changed; update isolation.' }
$source = $source.Replace('Software\Chiaki\Chiaki', $reg)
$isolated = Join-Path $OutputDirectory 'Launcher.isolated.cs'
[IO.File]::WriteAllText($isolated, $source, [Text.UTF8Encoding]::new($false))
$csc = Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
$exe = Join-Path $OutputDirectory 'launcher-tests.exe'
& $csc -nologo -target:exe -main:KbmLauncherTest -codepage:65001 "-out:$exe" $isolated (Join-Path $root 'kbm-launcher\Strings.cs') (Join-Path $root 'kbm-launcher\Controller.cs') (Join-Path $root 'test\kbm_launcher.cs')
if ($LASTEXITCODE) { exit $LASTEXITCODE }
& $exe $reg $OutputDirectory
exit $LASTEXITCODE
