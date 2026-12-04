# Trigger Looper Changelog

[English](#english) · [Français](#français) · [GitHub Releases](https://github.com/s0ca/A-RYTH-MATIK_CFW/releases)

## English

GitHub Actions builds the ATmega328P firmware for both Nano bootloader settings and compares the two HEX files. A successful build adds a downloadable HEX artifact to the workflow run. When a firmware change on `main` produces a different HEX, CI publishes the next patch release with the HEX and notes in English and French. Documentation-only changes get a build without a new release. If several pushes arrive in quick succession, the current tip of `main` is the release candidate.

Release notes are generated from commits that touch the firmware. Add these optional trailers to the end of a commit message to provide both translations.

```text
Changelog-EN: Add a shortcut for the pattern editor.
Changelog-FR: Ajoute un raccourci vers l’éditeur de pattern.
```

For either language without a trailer, the release uses the commit title. New entries are available on [GitHub Releases](https://github.com/s0ca/A-RYTH-MATIK_CFW/releases).

### v1.1.0

- Independent A/B lengths from 1 to 32 steps, with two OLED pages of 16 steps.
- A/B switches and fills wait for step 1 of the full loop. Older saves migrate as 16-step patterns.

### v1.0.0

- Six tracks with step editing, overdub and undo, A/B fills, ratchets, and live mutes.
- English OLED interface and persistent encoder direction.

## Français

GitHub Actions compile le firmware ATmega328P pour les deux réglages de bootloader du Nano et compare les deux fichiers HEX. Une compilation réussie met le HEX à disposition dans les artefacts du workflow. Quand un changement du firmware sur `main` produit un HEX différent, la CI publie la prochaine version patch avec le HEX et les notes en anglais et en français. Un changement de documentation lance une compilation sans nouvelle release. Si plusieurs mises à jour se suivent rapidement, la CI retient la version courante de `main` pour la publication.

Les notes de release sont générées à partir des commits qui touchent au firmware. Pour fournir les deux traductions, ajoute les lignes facultatives `Changelog-EN` et `Changelog-FR` en fin de message de commit, comme dans l’exemple anglais. Sans traduction pour une langue, les notes reprennent le titre du commit. Les nouvelles entrées sont dans les [releases GitHub](https://github.com/s0ca/A-RYTH-MATIK_CFW/releases).

### v1.1.0

- Longueurs A/B indépendantes de 1 à 32 pas et deux pages de 16 pas sur l’OLED.
- Les bascules A/B et les fills attendent le pas 1 de la boucle entière. Les anciennes sauvegardes sont reprises à 16 pas.

### v1.0.0

- Six pistes avec édition pas à pas, overdub et undo, fills A/B, ratchets et mutes en live.
- Interface OLED en anglais et sens de l’encodeur sauvegardé.
