# A small order form to try order.macro on. It saves nothing. Close it when you're done.
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$form = New-Object Windows.Forms.Form
$form.Text = 'Order form'
$form.StartPosition = 'CenterScreen'
$form.ClientSize = New-Object Drawing.Size 400, 210
$form.Font = New-Object Drawing.Font 'Segoe UI', 9

function Add($kind, $text, $x, $y, $width) {
    $control = New-Object "Windows.Forms.$kind"
    $control.Text = $text
    $control.Bounds = New-Object Drawing.Rectangle $x, $y, $width, 26
    $form.Controls.Add($control)
    $control
}

$null = Add Label 'Customer name:' 20 24 110
$null = Add TextBox '' 140 20 230
$null = Add Label 'Order note:' 20 64 110
$null = Add TextBox '' 140 60 230
$null = Add Button 'Save as' 140 105 100
$save = Add Button 'Save' 250 105 100
$state = Add Label 'Not saved yet' 20 160 300

# Takes a moment, like a real program, and then asks.
$timer = New-Object Windows.Forms.Timer
$timer.Interval = 1000
$timer.Add_Tick({
    $timer.Stop()
    $answer = [Windows.Forms.MessageBox]::Show($form, 'Keep this order?', 'Question', 'YesNo')
    $state.Text = if ($answer -eq 'Yes') { 'Order kept' } else { 'Order dropped' }
})
$save.Add_Click({ $state.Text = 'Working'; $timer.Start() })
[void]$form.ShowDialog()
