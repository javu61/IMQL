param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$InputFile,

    [Parameter(Position = 1)]
    [string]$OutputFile
)

$ErrorActionPreference = "Stop"

# Las rutas relativas se resuelven respecto al directorio actual (no al del script).
if (-not $OutputFile) {
    $OutputFile = "${InputFile}_bin"
}
# (compatible con Windows PowerShell 5.1: sin sobrecargas nuevas de .NET)
if ([System.IO.Path]::IsPathRooted($InputFile)) { $inputPath = $InputFile }
else { $inputPath = Join-Path $PWD.Path $InputFile }
if ([System.IO.Path]::IsPathRooted($OutputFile)) { $outputPath = $OutputFile }
else { $outputPath = Join-Path $PWD.Path $OutputFile }
$inputPath  = [System.IO.Path]::GetFullPath($inputPath)
$outputPath = [System.IO.Path]::GetFullPath($outputPath)

if (-not (Test-Path -LiteralPath $inputPath -PathType Leaf)) {
    throw "No existe el archivo: $inputPath"
}

if ($inputPath -eq $outputPath) {
    throw "El archivo de salida debe ser distinto del original."
}

# Leer ejecutable completo
[byte[]]$data = [System.IO.File]::ReadAllBytes($inputPath)

if ($data.Length -lt 8) {
    throw "Archivo demasiado pequeno para contener XTcc."
}

# Comprobar firma XTcc al final del archivo
$offset = $data.Length - 8

$signature = [System.Text.Encoding]::ASCII.GetString(
    $data, $offset, 4
)

if ($signature -cne "XTcc") {
    throw "No se encuentra la firma XTcc al final del archivo."
}

# Leer dataspace (32 bits, Big Endian)
[uint32]$dataspace =
    ([uint32]$data[$offset + 4] -shl 24) -bor
    ([uint32]$data[$offset + 5] -shl 16) -bor
    ([uint32]$data[$offset + 6] -shl 8)  -bor
    [uint32]$data[$offset + 7]

Write-Host "Dataspace: $dataspace bytes"

# Cabecera Q-emuLator de 30 bytes
[byte[]]$header = New-Object byte[] 30

# Firma de 18 bytes
$magic = [System.Text.Encoding]::ASCII.GetBytes(
    "]!QDOS File Header"
)

[Array]::Copy($magic, 0, $header, 0, 18)

# Longitud de cabecera: 15 palabras = 30 bytes
$header[18] = 0
$header[19] = 15

# Tipo QDOS = 1 (ejecutable)
$header[20] = 0
$header[21] = 1

# Dataspace Big Endian
$header[22] = [byte](($dataspace -shr 24) -band 255)
$header[23] = [byte](($dataspace -shr 16) -band 255)
$header[24] = [byte](($dataspace -shr 8) -band 255)
$header[25] = [byte]($dataspace -band 255)

# Bytes 26-29 reservados: cero

# Eliminar trailer XTcc y anteponer cabecera
$codeLength = $data.Length - 8

[byte[]]$result = New-Object byte[] ($header.Length + $codeLength)

[Array]::Copy($header, 0, $result, 0, $header.Length)
[Array]::Copy($data, 0, $result, $header.Length, $codeLength)

# Guardar nuevo ejecutable
[System.IO.File]::WriteAllBytes($outputPath, $result)

Write-Host "Generado: $outputPath"
Write-Host "Tamano codigo: $codeLength bytes"
Write-Host "Tipo QDOS: 1"
Write-Host "Dataspace: $dataspace bytes"