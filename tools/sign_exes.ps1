# port 2205: sign the built exes with this PC's own code-signing certificate (self-signed), so Windows and virus
# scanners see a signed program with a publisher name instead of an unsigned one.
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\sign_exes.ps1 build\pc\sho.exe build\pc\launcher.exe
# The certificate "sho-origins-native local build" is made once on each PC, in the current user's certificate store
# (Cert:\CurrentUser\My). Its private key is marked non-exportable, so it never leaves this PC and is never in the
# project folder. It can only sign code (no web or email use). No Windows trust list is changed (11-23).
# Windows shows the signature as "not trusted" unless tools\trust_signing_cert.bat is run (optional, one Windows
# "install this certificate?" prompt); signing works without that. Prints one line per file; exit code 1 if a file could not be signed.
param([Parameter(ValueFromRemainingArguments = $true)][string[]]$Files)
$ErrorActionPreference = 'Stop'
$subject = 'CN=sho-origins-native local build'

$cert = Get-ChildItem Cert:\CurrentUser\My -CodeSigningCert |
    Where-Object { $_.Subject -eq $subject -and $_.HasPrivateKey -and $_.NotAfter -gt (Get-Date).AddDays(30) } |
    Sort-Object NotAfter -Descending | Select-Object -First 1
if (-not $cert) {
    $cert = New-SelfSignedCertificate -Type CodeSigningCert -Subject $subject -FriendlyName 'sho-origins-native local build' `
        -CertStoreLocation Cert:\CurrentUser\My -KeyAlgorithm RSA -KeyLength 3072 -HashAlgorithm SHA256 `
        -KeyExportPolicy NonExportable -NotAfter (Get-Date).AddYears(5)
    Write-Output "made this PC's signing certificate: $subject ($($cert.Thumbprint))"
}

$bad = 0
foreach ($f in $Files) {
    if (-not (Test-Path -LiteralPath $f)) { continue }
    try {
        # no timestamp server: works offline; the signature stays valid while the certificate is (5 years)
        $null = Set-AuthenticodeSignature -LiteralPath $f -Certificate $cert -HashAlgorithm SHA256
    } catch {
        Write-Output "could not sign ${f}: $($_.Exception.Message)"; $bad = 1; continue
    }
    # "not trusted" (until trust_signing_cert.bat) is fine; what counts is that the file now carries our signature
    $sig = Get-AuthenticodeSignature -LiteralPath $f
    if ($sig.SignerCertificate -and $sig.SignerCertificate.Thumbprint -eq $cert.Thumbprint -and $sig.Status -ne 'HashMismatch') {
        Write-Output "signed ${f} ($($sig.Status))"
    } else {
        Write-Output "could not sign ${f}: $($sig.StatusMessage)"; $bad = 1
    }
}
exit $bad
