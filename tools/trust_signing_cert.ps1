# port 2206: make Windows trust this PC's own build certificate ("sho-origins-native local build", made by
# tools\sign_exes.ps1), so the signature on sho.exe / launcher.exe shows as valid instead of "not trusted".
# Adds only the certificate's public part to the current user's Trusted Root list (Cert:\CurrentUser\Root); the
# certificate can only sign code and its private key can't leave this PC. Windows itself asks once ("Do you want to
# install this certificate?"): Yes trusts it, No leaves everything as it was.
# Run by build.bat once per project folder after signing (TRUST=0 skips), or by hand with tools\trust_signing_cert.bat.
# Undo: certmgr.msc > Trusted Root Certification Authorities > Certificates > delete "sho-origins-native local build".
# Exit code: 0 trusted (now or before), 1 no certificate yet, 2 not trusted (No, or it failed).
$ErrorActionPreference = 'Stop'
$c = Get-ChildItem Cert:\CurrentUser\My -CodeSigningCert |
    Where-Object { $_.Subject -eq 'CN=sho-origins-native local build' -and $_.HasPrivateKey } |
    Sort-Object NotAfter -Descending | Select-Object -First 1
if (-not $c) { Write-Output 'no signing certificate yet (build.bat makes it when it signs)'; exit 1 }
# port 2207: the Root list is read through a fresh X509Store each time. PowerShell's Cert: drive keeps its first view of
# the store, so after Windows' "Yes" it still showed the certificate missing and 2206 wrongly logged "answered No".
function Test-Trusted([string]$thumb) {
    $r = New-Object System.Security.Cryptography.X509Certificates.X509Store('Root', 'CurrentUser')
    $r.Open('ReadOnly')
    try { return ($r.Certificates.Find('FindByThumbprint', $thumb, $false).Count -gt 0) } finally { $r.Close() }
}
if (Test-Trusted $c.Thumbprint) { Write-Output "already trusted: $($c.Subject) ($($c.Thumbprint))"; exit 0 }
try {
    $pub = New-Object System.Security.Cryptography.X509Certificates.X509Certificate2(, $c.RawData)
    $s = New-Object System.Security.Cryptography.X509Certificates.X509Store('Root', 'CurrentUser')
    $s.Open('ReadWrite'); $s.Add($pub); $s.Close()
} catch {
    # Windows' "No" ends up here (the add is cancelled)
    Write-Output "not trusted (Windows was answered No): $($_.Exception.Message)"; exit 2
}
if (Test-Trusted $c.Thumbprint) { Write-Output "trusted (Windows was answered Yes): $($c.Subject) ($($c.Thumbprint))"; exit 0 }
Write-Output 'not trusted: Windows did not add it'; exit 2
