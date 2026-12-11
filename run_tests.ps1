$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDir = Join-Path $projectRoot "test_outputs"

if (-not (Test-Path $outputDir)) {
    New-Item -ItemType Directory -Path $outputDir | Out-Null
}

Get-ChildItem -Path $outputDir -File -Filter "bowser_test_*" | Remove-Item -Force
Get-ChildItem -Path $outputDir -File -Filter "lint_check.exe" | Remove-Item -Force

$exePath = Join-Path $outputDir "BowserOS_test.exe"

g++ -std=c++17 -Wall -Wextra -pedantic `
    src/main.cpp `
    src/core/Estacion.cpp `
    src/core/GrafoMetro.cpp `
    src/ui/ConsolaUtils.cpp `
    src/ui/Animaciones.cpp `
    src/ui/MenuInteractivo.cpp `
    src/app/BowserOSApp.cpp `
    src/app/ModoPrueba.cpp `
    -o $exePath

if ($LASTEXITCODE -ne 0) {
    throw "No se pudo compilar Bowser OS para ejecutar las pruebas."
}

$tests = @(
    @{
        Name = "bowser_test_01_listado"
        Args = @("--test-listado")
    },
    @{
        Name = "bowser_test_02_mapa"
        Args = @("--test-mapa")
    },
    @{
        Name = "bowser_test_03_dijkstra_guadalajara_chapala"
        Args = @("--test-dijkstra", "Guadalajara Centro", "Chapala Plaza Central")
    },
    @{
        Name = "bowser_test_04_conexiones_estacion"
        Args = @("--test-conexiones-estacion", "Guadalajara Centro")
    },
    @{
        Name = "bowser_test_05_aisladas"
        Args = @("--test-aisladas")
    },
    @{
        Name = "bowser_test_06_dijkstra_zapopan_puerto_vallarta"
        Args = @("--test-dijkstra", "Zapopan Plaza Central", "Puerto Vallarta Plaza Central")
    },
    @{
        Name = "bowser_test_07_operaciones"
        Args = @("--test-operaciones")
    }
)

foreach ($test in $tests) {
    $outputFile = Join-Path $outputDir ($test.Name + "_salida.txt")
    $argLine = ($test.Args -join " ")
    $inputFile = Join-Path $outputDir ($test.Name + "_entrada.txt")
    $inputDescription = @(
        "Prueba: $($test.Name)"
        "Comando ejecutado:"
        "BowserOS_test.exe $argLine"
    )
    Set-Content -Path $inputFile -Value $inputDescription -Encoding UTF8
    & $exePath @($test.Args) | Set-Content -Path $outputFile -Encoding UTF8

    if ($LASTEXITCODE -ne 0) {
        throw "La prueba $($test.Name) fallo durante la ejecucion."
    }
}

Write-Host "Pruebas Bowser OS ejecutadas correctamente."
Write-Host "Archivos generados en: $outputDir"