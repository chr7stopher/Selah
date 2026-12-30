#Requires -Version 7.0
$ErrorActionPreference = 'Stop'
& "$PSScriptRoot/../tests/overlay-lab/scene.ps1" -SelfTest
# Probe shortcut ownership without sending any input. Release each successful
# registration on the same thread before testing another key or launching Selah.
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class SelahHotKeyProbe {
    [DllImport("user32.dll", SetLastError = true)]
    static extern bool RegisterHotKey(IntPtr hwnd, int id, uint modifiers, uint key);
    [DllImport("user32.dll", SetLastError = true)]
    static extern bool UnregisterHotKey(IntPtr hwnd, int id);
    [DllImport("shell32.dll", CharSet = CharSet.Unicode, ExactSpelling = true)]
    static extern uint ExtractIconExW(string file, int index, IntPtr large, out IntPtr small, uint count);
    [DllImport("user32.dll")]
    static extern bool DestroyIcon(IntPtr icon);
    public static void CheckSmallIcon(string path) {
        IntPtr icon;
        if (ExtractIconExW(path, -101, IntPtr.Zero, out icon, 1) != 1 || icon == IntPtr.Zero)
            throw new Exception("Windows could not extract the small taskbar relaunch icon");
        DestroyIcon(icon);
    }
    public static bool Available(uint key) {
        if (!RegisterHotKey(IntPtr.Zero, 0x534C, 0, key)) {
            int error = Marshal.GetLastWin32Error();
            if (error == 1409) return false; // ERROR_HOTKEY_ALREADY_REGISTERED
            throw new Exception("RegisterHotKey failed: " + error);
        }
        if (!UnregisterHotKey(IntPtr.Zero, 0x534C))
            throw new Exception("UnregisterHotKey failed: " + Marshal.GetLastWin32Error());
        return true;
    }
}
'@
function Assert-OverlayShortcuts([string]$stage) {
    foreach ($key in 'Insert', 'Left', 'Right', 'Up', 'Down') {
        $expectedFree = $stage -ne 'running' -or $key -ne 'Insert'
        $free = [SelahHotKeyProbe]::Available([System.Windows.Forms.Keys]$key)
        if ($free -ne $expectedFree) { throw "Unexpected shortcut state ($stage) for $key. Available = $free" }
    }
}
Assert-OverlayShortcuts 'before launch'
$zip = Resolve-Path 'dist/Selah-v2.1-Windows-x64.zip'
$expected = ((Get-Content "$zip.sha256" -Raw) -split '\s+')[0]
if ((Get-FileHash $zip -Algorithm SHA256).Hash -ne $expected) { throw 'Invalid ZIP digest' }
$root = Join-Path ([IO.Path]::GetTempPath()) ("Selah test " + [guid]::NewGuid())
$profilePath = Join-Path $root 'test data'
$oldData = $env:SELAH_DATA
$app = $null
try {
    Expand-Archive -LiteralPath $zip -DestinationPath $root
    $exe = Join-Path $root 'Selah/Selah.exe'
    if ((Get-Item $exe).VersionInfo.ProductVersion -ne '2.1.0') { throw 'Unexpected product version' }
    [SelahHotKeyProbe]::CheckSmallIcon($exe)
    Write-Host 'Windows extracted the small relaunch icon from Selah.exe.'
    $env:SELAH_DATA = $profilePath
    $app = Start-Process -FilePath $exe -WorkingDirectory $root -PassThru
    $until = [datetime]::UtcNow.AddSeconds(40)
    do {
        Start-Sleep -Milliseconds 300
        $app.Refresh()
        if ($app.HasExited) { throw "Selah exited during startup ($($app.ExitCode))" }
        $ready = $app.MainWindowTitle -match 'Welcome to Selah|What Jesus promises' -and
            $app.Responding -and (Test-Path (Join-Path $profilePath 'study.db'))
    } while (!$ready -and [datetime]::UtcNow -lt $until)
    if (!$ready) { throw "No reader window appeared. Last title was $($app.MainWindowTitle)" }
    Write-Host "Started $($app.MainWindowTitle) using the extracted Windows package"
    Assert-OverlayShortcuts 'running'
    if ($app.CloseMainWindow()) { [void]$app.WaitForExit(3000) }
} finally {
    $env:SELAH_DATA = $oldData
    if ($app -and !$app.HasExited) {
        $app.Kill()
        $app.WaitForExit()
    }
    if (Test-Path $root) { Remove-Item -LiteralPath $root -Recurse -Force }
}
Assert-OverlayShortcuts 'after exit'
Write-Host 'Insert registered at startup and released on exit. Hidden overlay left arrows free.'
