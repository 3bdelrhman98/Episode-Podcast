param([switch]$Save)

$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$exe = Join-Path (Split-Path -Parent $here) 'Source_Code\PodcastPlayer_clean.exe'
if (-not (Test-Path $exe)) {
    Write-Host 'PodcastPlayer_clean.exe not found. Run Source_Code\run.bat first.'
    exit 1
}

$order = 'T01','T02','T03','T04','T05a','T05b','T06','T07a','T07b','T07c','T08','T09','T10','T11','T12','T13',
         'X1','X2a','X2b','X3','X4','X5','X6','X7','X8','Trace'
$keepFolder = 'T07b','X2b'
$prompts = 'Enter your choice: |Choose an option: |Enter episode ID: |Enter title: |Enter duration \(minutes\): |' +
           'Enter position \(starting at 1\): |Enter episode ID to update: |New title: |New duration \(minutes\): |' +
           'Enter episode ID to remove: |Enter part of the title: |Enter episode ID to play: |Enter episode ID to add to Up Next: '
$menu = '\n-+ Main Menu -+\n[\s\S]*? 0\. Save and Exit\n'

$work = Join-Path ([IO.Path]::GetTempPath()) ('podcast_tests_' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory $work | Out-Null
$same = 0
$bad = 0

foreach ($name in $order) {
    $data = Join-Path $work 'episodes.txt'
    if ($keepFolder -notcontains $name -and (Test-Path $data)) { Remove-Item $data }
    if ($name -eq 'T07c') { Copy-Item (Join-Path $here 'inputs\damaged_episodes.txt') $data }

    $inputFile = Join-Path $here "inputs\$name.txt"
    $rawFile = Join-Path $work 'raw.txt'
    $p = Start-Process $exe -WorkingDirectory $work -RedirectStandardInput $inputFile -RedirectStandardOutput $rawFile -NoNewWindow -PassThru -Wait
    $raw = [IO.File]::ReadAllText($rawFile).Replace("`r`n", "`n")
    $answers = [IO.File]::ReadAllLines($inputFile)

    $script:next = 0
    $text = [Regex]::Replace($raw, $prompts, {
        param($m)
        $a = ''
        if ($script:next -lt $answers.Count) { $a = $answers[$script:next] }
        $script:next++
        $m.Value + $a + "`n"
    })
    $first = [Regex]::Match($text, $menu)
    $cut = $first.Index + $first.Length
    $text = $text.Substring(0, $cut) + [Regex]::Replace($text.Substring($cut), $menu, "`n")
    $text = $text.Replace("`n", "`r`n")

    $saved = Join-Path $here "outputs\$name.txt"
    if ($Save) { [IO.File]::WriteAllText($saved, $text) }
    $ok = ($p.ExitCode -eq 0) -and ($script:next -eq $answers.Count) -and (Test-Path $saved) -and ([IO.File]::ReadAllText($saved) -ceq $text)
    if ($ok) { $same++; Write-Host "$name  OK" } else { $bad++; Write-Host "$name  DIFFERENT (exit $($p.ExitCode), prompts $($script:next), answers $($answers.Count))" }
}

Remove-Item -Recurse -Force $work
Write-Host "$same of $($order.Count) scenarios gave the saved output."
if ($bad -gt 0) { exit 1 }
