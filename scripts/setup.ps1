param([string]$GameData = '', [switch]$Clean)
& (Join-Path $PSScriptRoot '..\tools\setup.ps1') @PSBoundParameters
