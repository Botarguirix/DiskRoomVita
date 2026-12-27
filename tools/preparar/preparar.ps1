# Prepara los archivos del juego para la PS Vita a partir de TU copia de Steam.
# Solo COPIA los originales, sin convertir nada: la conversion la hace la propia Vita la primera vez.
# Lo unico que baja son los iconos de los logros, de los servidores publicos de Steam (opcional). No envia nada tuyo. Uso: PREPARAR.bat   o   preparar.ps1 -Juego "D:\...\Disc Room"
param([string]$Juego = "", [string]$Salida = "", [switch]$Forzar)
$ErrorActionPreference = "Stop"
$APPID = "1229580"
$SHA = "E5F248545DB714413592076AA050A62EFF46113127CD6623669CFA3A7B2301F1"   # data.win de la version 21422241
if (-not $Salida) { $Salida = Join-Path $PSScriptRoot "para_la_vita" }

function Fallo([string]$t) { Write-Host "`nERROR: $t" -ForegroundColor Red; exit 1 }

$steam = @()
foreach ($k in "HKCU:\Software\Valve\Steam", "HKLM:\SOFTWARE\WOW6432Node\Valve\Steam") {
    $v = Get-ItemProperty $k -ErrorAction SilentlyContinue
    if ($v) { foreach ($p in $v.SteamPath, $v.InstallPath) { if ($p) { $steam += $p.Replace("/", "\") } } }
}
$steam = @($steam | Sort-Object -Unique)

if (-not $Juego) {
    $bib = @($steam)
    foreach ($s in $steam) {
        $vdf = Join-Path $s "steamapps\libraryfolders.vdf"
        if (Test-Path $vdf) { foreach ($m in [regex]::Matches((Get-Content $vdf -Raw), '"path"\s+"([^"]+)"')) { $bib += $m.Groups[1].Value.Replace("\\", "\") } }
    }
    foreach ($b in $bib) { $c = Join-Path $b "steamapps\common\Disc Room"; if (Test-Path -LiteralPath (Join-Path $c "data.win")) { $Juego = $c; break } }
}
if (-not $Juego) { $Juego = (Read-Host "No encuentro el juego. Arrastra aqui la carpeta 'Disc Room' y pulsa Intro").Trim('"', ' ') }
$datos = Join-Path $Juego "data.win"
if (-not (Test-Path -LiteralPath $datos)) { Fallo "en '$Juego' no hay data.win. En Steam: clic derecho en Disc Room > Administrar > Ver archivos locales." }
Write-Host "Juego encontrado en: $Juego"

Write-Host "Comprobando la version..."
if ((Get-FileHash -LiteralPath $datos -Algorithm SHA256).Hash -ne $SHA) {
    if (-not $Forzar) { Fallo "este data.win no es el de la version probada (Steam, build 21422241). Actualiza el juego en Steam. Para intentarlo igualmente: PREPARAR.bat -Forzar" }
    Write-Host "AVISO: version distinta de la probada; sigue por -Forzar." -ForegroundColor Yellow
}

$dest = Join-Path $Salida "diskroom"
New-Item -ItemType Directory -Force $dest | Out-Null
$lista = @(Get-ChildItem -LiteralPath $Juego -File | Where-Object { $_.Extension -notin ".exe", ".dll" })
$n = 0
foreach ($f in $lista) {
    $n++; Write-Progress -Activity "Copiando" -Status $f.Name -PercentComplete (100 * $n / $lista.Count)
    Copy-Item -LiteralPath $f.FullName -Destination (Join-Path $dest $f.Name) -Force
}
Write-Progress -Activity "Copiando" -Completed
$logros = $false
foreach ($s in $steam) {
    $e = Join-Path $s "appcache\stats\UserGameStatsSchema_$APPID.bin"
    if (Test-Path -LiteralPath $e) { Copy-Item -LiteralPath $e -Destination $dest -Force; $logros = $true; break }
}

# Iconos de los logros: el archivo de Steam solo trae sus nombres. Es un arbol de claves (0 rama, 1 texto, 2 numero, 8 fin)
function Leer-Texto { $f = [Array]::IndexOf($script:b, [byte]0, $script:p); if ($f -lt 0) { throw "archivo incompleto" }; $t = [Text.Encoding]::UTF8.GetString($script:b, $script:p, $f - $script:p); $script:p = $f + 1; $t }
function Leer-Rama {
    $o = @{}
    while ($script:p -lt $script:b.Length) {
        $t = $script:b[$script:p]; $script:p++
        if ($t -eq 8) { break }
        $k = Leer-Texto
        if ($t -eq 0) { $o[$k] = Leer-Rama } elseif ($t -eq 1) { $o[$k] = Leer-Texto } else { $script:p += 4 }
    }
    $o
}
function Buscar-Logros($o) {
    if ($o["name"] -is [string] -and $o["display"] -is [hashtable]) { $o }
    foreach ($v in $o.Values) { if ($v -is [hashtable]) { Buscar-Logros $v } }
}
if ($logros) {
    try {
        $script:b = [IO.File]::ReadAllBytes((Join-Path $dest "UserGameStatsSchema_$APPID.bin")); $script:p = 0
        $todos = @(Buscar-Logros (Leer-Rama))
        $carpeta = Join-Path $dest "logros"; New-Item -ItemType Directory -Force $carpeta | Out-Null
        [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
        $ProgressPreference = "SilentlyContinue"
        Write-Host "Bajando los iconos de los logros de Steam..."
        $bien = 0; $total = 0
        foreach ($a in $todos) {
            foreach ($par in @(@("icon", ""), @("icon_gray", "_gris"))) {
                $h = $a["display"][$par[0]]
                if ($a["name"] -notmatch '^a\d+$' -or $h -notmatch '^[0-9a-f]{40}\.jpg$') { continue }
                $total++; $d = Join-Path $carpeta ($a["name"] + $par[1] + ".jpg")
                try { Invoke-WebRequest -UseBasicParsing -TimeoutSec 20 -Uri "https://cdn.cloudflare.steamstatic.com/steamcommunity/public/images/apps/$APPID/$h" -OutFile $d; $bien++ } catch { }
            }
        }
        Write-Host "Iconos de logros: $bien de $total"
    } catch { Write-Host "No pude preparar los iconos de los logros (opcional): $($_.Exception.Message)" }
}
$musica = @(Get-ChildItem -LiteralPath $dest -Filter *.ogg).Count
Write-Host "`nListo: $($lista.Count) archivos ($musica de sonido) en:`n  $dest" -ForegroundColor Green
if (-not $logros) { Write-Host "No encontre los nombres de los logros de Steam (opcional)." }
Write-Host @"

Ahora, con VitaShell:
  1. Copia la carpeta 'diskroom' a  ux0:data/   (queda ux0:data/diskroom/data.win)
  2. Instala DiscRoom.vpk
La primera vez la consola tarda un par de minutos en preparar las imagenes.
These files are yours: do not share them.
"@
