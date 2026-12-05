# A-RYTH-MATIK_CFW

[English](#english) · [Français](#français)

## English

Custom firmware for Modulove’s A‑RYTH‑MATIK. Each firmware has its own folder with its Arduino sketch.

| Firmware | Description | Documentation |
|---|---|---|
| [Trigger Looper](ARYTHMATIK_TriggerLooper/#english) | Six-track trigger looper with 1–32 steps per pattern, overdub, ratchets, live mutes, per-track fills, and configurable RST (Fill, Reset, or A/B). | [English](ARYTHMATIK_TriggerLooper/MANUAL-EN.md) · [French](ARYTHMATIK_TriggerLooper/MANUEL-FR.md) |
| [Trigger Router](ARYTHMATIK_TriggerRouter/#english) | Routes hits to six outputs by group size, programmed step, time between hits, external switch trigger, or a weighted random draw. | [English](ARYTHMATIK_TriggerRouter/MANUAL-EN.md) · [French](ARYTHMATIK_TriggerRouter/MANUEL-FR.md) |
| [Patch Responder](ARYTHMATIK_PatchResponder/) | Sends four triggers in sequence, advancing on each external return. | [Arduino sketch](ARYTHMATIK_PatchResponder/ARYTHMATIK_PatchResponder.ino) |

[GitHub releases and HEX downloads](https://github.com/s0ca/A-RYTH-MATIK_CFW/releases) · [Modulove hardware project](https://github.com/modulove/A-RYTH-MATIK)

On pull requests and pushes to `main`, [GitHub Actions](https://github.com/s0ca/A-RYTH-MATIK_CFW/actions/workflows/firmwares.yml) builds all three firmwares for both Nano ATmega328P bootloaders. On `main`, the candidate and the latest release of each firmware are rebuilt on the same runner. A different HEX triggers a release in that firmware’s own version series. For Patch Responder, its first committed firmware is the comparison baseline until the first release. Release notes use the optional `Changelog-EN` and `Changelog-FR` commit trailers.

## Français

Firmwares alternatifs pour l’A‑RYTH‑MATIK de Modulove. Chaque firmware a son propre dossier avec son sketch Arduino.

| Firmware | Description | Documentation |
|---|---|---|
| [Trigger Looper](ARYTHMATIK_TriggerLooper/#français) | Looper de triggers sur six pistes, de 1 à 32 pas par pattern, avec overdub, ratchets, mutes en live, fills par piste et RST configurable (Fill, Reset ou A/B). | [Français](ARYTHMATIK_TriggerLooper/MANUEL-FR.md) · [Anglais](ARYTHMATIK_TriggerLooper/MANUAL-EN.md) |
| [Trigger Router](ARYTHMATIK_TriggerRouter/#français) | Répartiteur de frappes sur six sorties, par groupes, par pas, selon l’intervalle, par commutation externe ou par tirage aléatoire pondéré. | [Français](ARYTHMATIK_TriggerRouter/MANUEL-FR.md) · [Anglais](ARYTHMATIK_TriggerRouter/MANUAL-EN.md) |
| [Patch Responder](ARYTHMATIK_PatchResponder/) | Envoie quatre triggers à la suite et attend un retour externe à chaque pas. | [Sketch Arduino](ARYTHMATIK_PatchResponder/ARYTHMATIK_PatchResponder.ino) |

[Releases GitHub et fichiers HEX](https://github.com/s0ca/A-RYTH-MATIK_CFW/releases) · [Projet matériel Modulove](https://github.com/modulove/A-RYTH-MATIK)

Sur les pull requests et les pushes sur `main`, [GitHub Actions](https://github.com/s0ca/A-RYTH-MATIK_CFW/actions/workflows/firmwares.yml) compile les trois firmwares pour les deux bootloaders du Nano ATmega328P. Sur `main`, chaque candidat et la dernière version de son firmware sont recompilés sur le même runner. Un HEX différent déclenche une release dans la série de versions propre à ce firmware. Pour Patch Responder, le premier firmware commité sert de référence jusqu’à la première release. Les notes utilisent les lignes facultatives `Changelog-EN` et `Changelog-FR` en fin de message de commit.
