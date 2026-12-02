$ErrorActionPreference = 'Stop'
$nccMsvcTools = Get-ChildItem 'C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC' -Directory | Sort-Object Name -Descending | Select-Object -First 1
$env:INCLUDE = "$($nccMsvcTools.FullName)/include;C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/ucrt;C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/shared;C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/um"
$env:LIB = "$($nccMsvcTools.FullName)/lib/x64;C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/ucrt/x64;C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/um/x64"
$nccSources = Get-ChildItem NCC/NCC -Filter '*.c' | ForEach-Object FullName
& 'C:/Program Files/LLVM/bin/clang.exe' -std=c2x -Wall -Wextra -Werror -Wshadow -Wno-unused-parameter -D_CRT_SECURE_NO_WARNINGS -g -O0 -fsanitize=address -fuse-ld=lld @nccSources -o build-ncc/ncc-asan.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& 'C:/Program Files/LLVM/bin/clang.exe' -std=c2x -Wall -Wextra -Werror -Wshadow -Wno-unused-parameter -D_CRT_SECURE_NO_WARNINGS -g -O0 -fsanitize=address -fuse-ld=lld NCC/tests/test_host.c NCC/NCC/float.c NCC/NCC/memory.c NCC/NCC/os.c -o build-ncc/test-host-asan.exe
exit $LASTEXITCODE
