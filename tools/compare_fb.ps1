param(
    [Parameter(Mandatory=$true)][string]$PcPath,
    [Parameter(Mandatory=$true)][string]$QlPath
)

$ErrorActionPreference = 'Stop'
$ExpectedLength = 32768

try {
    $pc = [System.IO.File]::ReadAllBytes($PcPath)
    $ql = [System.IO.File]::ReadAllBytes($QlPath)
} catch {
    Write-Error $_.Exception.Message
    exit 2
}

if ($pc.Length -ne $ql.Length) {
    Write-Host "ERROR: tamaños distintos: PC=$($pc.Length) QL=$($ql.Length)"
    exit 1
}
if ($pc.Length -ne $ExpectedLength) {
    Write-Host "ERROR: se esperaban $ExpectedLength bytes, PC=$($pc.Length) QL=$($ql.Length)"
    exit 1
}

$pcSum = [uint64]0
$qlSum = [uint64]0
$first = -1
$differences = 0
$examples = @()

for ($i = 0; $i -lt $pc.Length; $i++) {
    $pcSum = $pcSum + [uint64]($pc[$i])
    $qlSum = $qlSum + [uint64]($ql[$i])
    if ($pc[$i] -ne $ql[$i]) {
        if ($first -lt 0) {
            $first = $i
        }
        $differences++
        if ($examples.Count -lt 20) {
            $line = [int][math]::Floor($i / 128)
            $byteInLine = $i % 128
            $example = 'offset={0} linea={1} byte_linea={2} PC=0x{3:X2} QL=0x{4:X2}' -f $i, $line, $byteInLine, $pc[$i], $ql[$i]
            $examples += $example
        }
    }
}

if ($differences -gt 0) {
    $line = [int][math]::Floor($first / 128)
    $byteInLine = $first % 128
    $pair = [int][math]::Floor($byteInLine / 2)
    $plane = $byteInLine % 2
    Write-Host "ERROR: $differences bytes distintos; primero offset=$first linea=$line byte_linea=$byteInLine par=$pair plano=$plane"
    Write-Host "Checksum PC=$pcSum QL=$qlSum"
    $examples | ForEach-Object { Write-Host $_ }
    exit 1
}

Write-Host "OK: $($pc.Length) bytes idénticos; checksum=$pcSum"
