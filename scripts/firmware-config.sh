#!/usr/bin/env bash
# Sourced by the build and release entry points.
firmware_id=${1:?A firmware ID is required}
initial_ref=
initial_version=
case "$firmware_id" in
  trigger-looper)
    sketch=ARYTHMATIK_TriggerLooper
    firmware_title="Trigger Looper"
    release_latest=true
    ;;
  trigger-router)
    sketch=ARYTHMATIK_TriggerRouter
    firmware_title="Trigger Router"
    release_latest=false
    ;;
  patch-responder)
    sketch=ARYTHMATIK_PatchResponder
    firmware_title="Patch Responder"
    release_latest=false
    # Compare against the firmware first committed to main until a release exists.
    initial_ref=e62c927d74629b3a17060e6ef67f3c1f93c86b10
    initial_version=0.1.0
    ;;
  *)
    echo "Unknown firmware: $firmware_id" >&2
    exit 1
    ;;
esac
