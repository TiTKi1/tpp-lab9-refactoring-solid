# Компілює дослівний початковий код системи управління бібліотекою і виводить
# лише основні рядки помилок (код не компілюється через const-коректність).
# Запуск із кореня проєкту:
#   powershell -NoProfile -ExecutionPolicy Bypass -File scripts\show_original_errors.ps1
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.Encoding]::UTF8

cmake --preset broken 2>&1 | Out-Null
cmake --build --preset broken 2>&1 |
    ForEach-Object { "$_" } |
    Where-Object { $_ -match 'error C\d+: \S' } |
    ForEach-Object { ($_ -replace '\s*\[[^\]]*\.vcxproj\]\s*$', '') -replace '^.*\\library\\legacy\\', 'library\legacy\' } |
    Select-Object -Unique
