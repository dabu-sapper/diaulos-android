#!/usr/bin/env bash
# Sign an unsigned Gradle release APK and reject a key that would break installed updates.
# Usage: tools/sign_android.sh <unsigned.apk> <signed.apk>; secrets ANDROID_KEYSTORE_BASE64, ANDROID_KEYSTORE_PASSWORD,
# optional ANDROID_KEY_ALIAS (default diaulos)
set -euo pipefail

signer="$ANDROID_HOME/build-tools/36.0.0/apksigner"
keystore=$(mktemp)
trap 'rm -f "$keystore"' EXIT
printf '%s' "$ANDROID_KEYSTORE_BASE64" | base64 --decode > "$keystore"
unset ANDROID_KEYSTORE_BASE64
"$signer" sign --ks "$keystore" --ks-key-alias "${ANDROID_KEY_ALIAS:-diaulos}" --ks-pass env:ANDROID_KEYSTORE_PASSWORD \
    --v4-signing-enabled false --out "$2" "$1"
unset ANDROID_KEYSTORE_PASSWORD
# ANDROID_CERT_SHA256 (a repository variable) pins the publishing key once it is known
"$signer" verify --print-certs "$2" | tee /dev/stderr | if [ -n "${ANDROID_CERT_SHA256:-}" ]; then
    grep -Fx "Signer #1 certificate SHA-256 digest: $ANDROID_CERT_SHA256"
else
    cat >/dev/null
fi
