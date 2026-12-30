#Requires -Version 5.1
using namespace System.Drawing
using namespace System.Windows.Forms

# Run in its own PowerShell window. Only events delivered to this form count.
param([switch]$Borderless, [switch]$SelfTest)

$ErrorActionPreference = 'Stop'
if ($env:OS -ne 'Windows_NT') { throw 'This scene requires a Windows desktop.' }
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
[Application]::EnableVisualStyles()

$form = [Form]::new()
$form.Text = 'Selah overlay lab'
$form.KeyPreview = $true
$form.StartPosition = 'CenterScreen'
$form.ClientSize = [Size]::new(960, 540)
$form.MinimumSize = [Size]::new(640, 400)
if ($Borderless) {
    $form.StartPosition = 'Manual'
    $form.FormBorderStyle = 'None'
    $form.Bounds = [Screen]::PrimaryScreen.Bounds
}

$scene = [PictureBox]::new()
$scene.Dock = 'Fill'
$scene.BackColor = [ColorTranslator]::FromHtml('#11202d')
$form.Controls.Add($scene)
$stats = @{ focused = $false; losses = 0; clicks = 0; spaces = 0; last = '-'; arrows = 0; lastArrow = '-' }
$arrows = @([Keys]::Left, [Keys]::Right, [Keys]::Up, [Keys]::Down)
$form.Add_Activated({ $stats.focused = $true })
$form.Add_Deactivate({
    $stats.focused = $false
    $stats.losses++
})
# Treat arrows as input instead of Windows Forms focus navigation.
$form.Add_PreviewKeyDown({
    param($sender, $key)
    if ($key.KeyCode -in $arrows) { $key.IsInputKey = $true }
})
$onKeyDown = {
    param($sender, $key)
    if ($key.KeyCode -eq [Keys]::Escape) { $form.Close() }
    if ($key.KeyCode -eq [Keys]::Space) { $stats.spaces++ }
    if ($key.KeyData -in $arrows) {
        $stats.arrows++
        $stats.lastArrow = $key.KeyCode.ToString()
    }
}
$form.Add_KeyDown($onKeyDown)
$scene.Add_MouseDown({
    param($sender, $click)
    $stats.clicks++
    $stats.last = '{0}, {1}' -f $click.X, $click.Y
})

$title = [Font]::new('Segoe UI', 30, [FontStyle]::Bold, [GraphicsUnit]::Pixel)
$body = [Font]::new('Segoe UI', 17, [GraphicsUnit]::Pixel)
$blue = [SolidBrush]::new([ColorTranslator]::FromHtml('#87d4ff'))
$track = [SolidBrush]::new([ColorTranslator]::FromHtml('#394f62'))
$clock = [Diagnostics.Stopwatch]::StartNew()
$timer = [System.Windows.Forms.Timer]::new()
$timer.Interval = 33
$timer.Add_Tick({ $scene.Invalidate() })
function Draw-OverlayLabFrame([Graphics]$g, [int]$w, [int]$h, [double]$seconds) {
    $g.SmoothingMode = 'AntiAlias'
    if ($w -lt 100 -or $h -lt 100) { return }
    $y = [int]($h / 2)
    $x = 40 + [int](($w - 80) * (1 - [Math]::Cos($seconds)) / 2)
    $g.FillRectangle($track, 40, $y, ($w - 80), 2)
    $g.FillEllipse([Brushes]::Gold, ($x - 9), ($y - 9), 18, 18)

    $g.DrawString('SELAH   /   OVERLAY LAB', $body, $blue, 32, 24)
    if ($stats.focused) {
        $g.DrawString('Scene has focus', $title, [Brushes]::White, 31, 52)
    } else {
        $g.DrawString('Scene lost focus', $title, [Brushes]::Gold, 31, 52)
    }
    $counts = 'Focus losses   {0}      Clicks   {1}      Space   {2}' -f $stats.losses, $stats.clicks, $stats.spaces
    $g.DrawString($counts, $body, $blue, 32, 107)
    $g.DrawString("Arrows   $($stats.arrows)      Last arrow   $($stats.lastArrow)", $body, $blue, 32, 134)
    # Leave the lower right free for the verse card.
    $labels = @(
        "Last click    $($stats.last)"
        'Clicks and Space should always count.'
        'Arrows should count only with the card off.'
        'Esc closes the scene.'
    )
    $top = $h - 142
    foreach ($label in $labels) {
        if ($SelfTest -and (32 + $g.MeasureString($label, $body).Width -gt 420)) {
            throw "Label overlaps the reserved area: $label"
        }
        $ink = if ($top -lt ($h - 90)) { [Brushes]::White } else { $blue }
        $g.DrawString($label, $body, $ink, 32, $top)
        $top += 29
    }
}
$scene.Add_Paint({
    param($sender, $paint)
    Draw-OverlayLabFrame $paint.Graphics $sender.ClientSize.Width $sender.ClientSize.Height $clock.Elapsed.TotalSeconds
})

try {
    if ($SelfTest) {
        # Exercise the same painter without displaying a window or moving focus.
        $image = [Bitmap]::new(960, 540)
        $graphics = [Graphics]::FromImage($image)
        try {
            $stats.last = '959, 539'
            foreach ($code in $arrows) {
                & $onKeyDown $form ([KeyEventArgs]::new($code))
                if ($stats.lastArrow -ne $code.ToString()) { throw "Missing arrow label for $code" }
            }
            if ($stats.arrows -ne 4) { throw 'Expected four arrow presses.' }
            $positions = @(40, 169, 480, 791, 920)
            for ($i = 0; $i -lt $positions.Count; $i++) {
                $stats.focused = ($i -gt 0)
                $graphics.Clear($scene.BackColor)
                Draw-OverlayLabFrame $graphics 960 540 ($i * [Math]::PI / 4)
                if ($image.GetPixel($positions[$i], 270).ToArgb() -ne [Color]::Gold.ToArgb()) {
                    throw "Missing motion marker in frame $i"
                }
            }
            Write-Output 'Overlay lab painted five frames offscreen.'
        } finally {
            $graphics.Dispose()
            $image.Dispose()
        }
        return
    }
    $timer.Start()
    [Application]::Run($form)
} finally {
    $timer.Dispose()
    $form.Dispose()
    $title.Dispose()
    $body.Dispose()
    $blue.Dispose()
    $track.Dispose()
}
