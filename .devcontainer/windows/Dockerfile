# escape=`

# Windows Server Core LTSC 2025 image.
ARG FROM_IMAGE=mcr.microsoft.com/windows/servercore:ltsc2025

# 1: Toolchain (MSVC, MSYS2, NASM, MinGit, Bazel)
FROM ${FROM_IMAGE} AS toolchain

SHELL ["powershell", "-Command", "$ErrorActionPreference = 'Stop'; $ProgressPreference = 'SilentlyContinue';"]

# Install MSVC
RUN Write-Host 'Downloading Visual Studio Build Tools...'; `
    New-Item -ItemType Directory -Force -Path C:\TEMP; `
    Invoke-WebRequest -Uri 'https://aka.ms/vs/17/release/vs_buildtools.exe' -OutFile C:\TEMP\vs_buildtools.exe; `
    Write-Host 'Installing Visual Studio Build Tools (VCTools and Windows SDK)...'; `
    $proc = Start-Process -FilePath C:\TEMP\vs_buildtools.exe -ArgumentList `
        '--quiet', '--wait', '--norestart', '--nocache', `
        '--installPath', 'C:\BuildTools', `
        '--add', 'Microsoft.VisualStudio.Workload.VCTools', `
        '--includeRecommended' `
        -PassThru -Wait; `
    if ($proc.ExitCode -ne 0 -and $proc.ExitCode -ne 3010) { `
        throw ('Visual Studio Build Tools installation failed with exit code: ' + $proc.ExitCode); `
    } `
    Remove-Item -Force C:\TEMP\vs_buildtools.exe

# Install MSYS2 and build utilities (make, m4, nasm, diffutils, patch)
RUN Write-Host 'Downloading MSYS2 base installer...'; `
    Invoke-WebRequest -Uri 'https://github.com/msys2/msys2-installer/releases/download/nightly-x86_64/msys2-base-x86_64-latest.sfx.exe' -OutFile C:\TEMP\msys2.sfx.exe; `
    Write-Host 'Extracting MSYS2 to C:\msys64...'; `
    $proc = Start-Process -FilePath C:\TEMP\msys2.sfx.exe -ArgumentList '-y', '-oC:\' -PassThru -Wait; `
    if ($proc.ExitCode -ne 0) { throw ('MSYS2 extraction failed with exit code: ' + $proc.ExitCode); } `
    Remove-Item -Force C:\TEMP\msys2.sfx.exe; `
    Write-Host 'Installing MSYS2 packages (make, m4, nasm, diffutils, patch, tar)...'; `
    & C:\msys64\usr\bin\bash.exe -lc 'pacman -Sy --noconfirm --needed make m4 nasm diffutils patch tar'

# Install NASM to C:\Program Files\NASM 
# rules_foreign_cc in third_party searches for "/c/Program Files/NASM".
RUN Write-Host 'Downloading NASM win64...'; `
    Invoke-WebRequest -Uri 'https://www.nasm.us/pub/nasm/releasebuilds/2.16.03/win64/nasm-2.16.03-win64.zip' -OutFile C:\TEMP\nasm.zip; `
    Expand-Archive -Path C:\TEMP\nasm.zip -DestinationPath C:\TEMP\nasm; `
    New-Item -ItemType Directory -Force -Path 'C:\Program Files\NASM'; `
    Copy-Item -Path 'C:\TEMP\nasm\nasm-*\*' -Destination 'C:\Program Files\NASM' -Recurse -Force; `
    Remove-Item -Recurse -Force C:\TEMP\nasm, C:\TEMP\nasm.zip

# Install Git (MinGit at C:\Program Files\Git and MSYS2 git)
# Required by tools/fetch_version.bat and CMake FindGit (e.g. x265 Version.cmake)
RUN Write-Host 'Downloading MinGit...'; `
    Invoke-WebRequest -Uri 'https://github.com/git-for-windows/git/releases/download/v2.48.1.windows.1/MinGit-2.48.1-64-bit.zip' -OutFile C:\TEMP\mingit.zip; `
    New-Item -ItemType Directory -Force -Path 'C:\Program Files\Git'; `
    Expand-Archive -Path C:\TEMP\mingit.zip -DestinationPath 'C:\Program Files\Git'; `
    Remove-Item -Force C:\TEMP\mingit.zip; `
    '[safe]' | Set-Content 'C:\Program Files\Git\etc\gitconfig' -Encoding ascii; `
    'directory = *' | Add-Content 'C:\Program Files\Git\etc\gitconfig' -Encoding ascii; `
    Write-Host 'Installing MSYS2 git package...'; `
    & C:\msys64\usr\bin\bash.exe -lc 'pacman -Sy --noconfirm --needed git'; `
    '[safe]' | Set-Content 'C:\msys64\etc\gitconfig' -Encoding ascii; `
    'directory = *' | Add-Content 'C:\msys64\etc\gitconfig' -Encoding ascii

# Install Bazel (matching .bazelversion 9.3.0) and Bazelisk
RUN Write-Host 'Downloading Bazel and Bazelisk...'; `
    New-Item -ItemType Directory -Force -Path C:\bin; `
    Invoke-WebRequest -Uri 'https://github.com/bazelbuild/bazel/releases/download/9.3.0/bazel-9.3.0-windows-x86_64.exe' -OutFile C:\bin\bazel.exe; `
    Invoke-WebRequest -Uri 'https://github.com/bazelbuild/bazelisk/releases/latest/download/bazelisk-windows-amd64.exe' -OutFile C:\bin\bazelisk.exe

# Configure system environment variables and developer settings
RUN [Environment]::SetEnvironmentVariable('Path', 'C:\bin;C:\msys64\usr\bin;C:\Program Files\NASM;C:\Program Files\Git\cmd;' + $env:Path, [EnvironmentVariableTarget]::Machine); `
    reg add 'HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\AppModelUnlock' /t REG_DWORD /f /v 'AllowDevelopmentWithoutDevLicense' /d 1

# Environment settings for Bazel and rules_foreign_cc
# Windows container base images use 'Path' (mixed case). In Dockerfile ENV,
# ${PATH} expands to empty string, which would strip Windows system directories.
# We explicitly include all required directories along with Windows System32.
ENV BAZEL_SH="C:/msys64/usr/bin/bash.exe" `
    MSYSTEM="MSYS" `
    BAZEL_VC="C:\BuildTools\VC" `
    PATH="C:\bin;C:\msys64\usr\bin;C:\Program Files\NASM;C:\Program Files\Git\cmd;C:\Windows\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0"

# Build resolve_codecs_kit bundle
FROM toolchain AS builder

WORKDIR C:\workspace

# Use cmd shell for native batch and operator support
SHELL ["cmd", "/S", "/C"]

# Copy workspace repository
COPY . .

# Build the bundle, stage the output zip to C:\out
RUN call C:\BuildTools\Common7\Tools\VsDevCmd.bat -arch=amd64 && `
    bazel build //:resolve_codecs_kit_dvcp_bundle && `
    (if not exist C:\out mkdir C:\out) && `
    copy /Y C:\workspace\bazel-bin\resolve_codecs_kit-windows-x86_64.zip C:\out\ && `
    bazel shutdown && `
    (if exist C:\b rmdir /s /q C:\b || echo Cleaned)

CMD ["powershell.exe", "-NoLogo", "-Command", "Write-Host 'Bundle successfully built at C:\out\resolve_codecs_kit-windows-x86_64.zip'"]

# Export stage
FROM scratch AS export
COPY --from=builder C:\out\resolve_codecs_kit-windows-x86_64.zip /
