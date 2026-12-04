# Trigger Router

[Français](#français) · [English](#english)

## Français

Le Trigger Router répartit une séquence de triggers entre les six sorties de l’A‑RYTH‑MATIK. Branche la séquence sur `CLK` et les sorties sur des voix, enveloppes ou autres entrées trigger. Chaque front montant sur `CLK` traite une frappe à son timing d’origine.

| Mode | Répartition | Action de `RST` sur front montant |
|---|---|---|
| **Groups** | Chaque sortie reçoit de 0 à 16 coups consécutifs avant de passer à la suivante. Zéro saute la sortie. Les valeurs de départ jouent `1, 1, 2, 3, 3, 3` en boucle. | Repartir du premier groupe actif. |
| **Steps** | Boucle de 1 à 16 destinations, avancée d’un pas par frappe. Choisis `OUT 1–6` ou `-` pour un silence. La boucle initiale joue `1, 2, 3, 4, 5, 6`. | Repartir du pas 1. |
| **Interval** | La durée depuis la frappe précédente choisit la sortie. Avec les seuils initiaux, une durée < 35 ms joue `OUT 1`, puis < 70, 120, 200 et 350 ms jouent respectivement les sorties 2 à 5. À partir de 350 ms, c’est `OUT 6`. Les cinq seuils sont réglables par crans de 5 ms, de 5 à 1000 ms, dans l’ordre croissant. | Oublier la frappe précédente. Le premier coup après un reset, un changement de mode ou 10 s de silence joue `OUT 6`. |
| **Switch** | Toutes les frappes vont vers la sortie sélectionnée. Règle le nombre de sorties utilisées (1 à 6) et choisis la sortie de départ avec **Route**. | Passer à la sortie suivante et revenir à la première après la dernière. |
| **Random** | Tire une sortie à chaque frappe. Règle les poids de 0 à 16. Zéro coupe la sortie, et un poids plus élevé la rend plus fréquente. Par défaut, les six poids valent 1 et **No repeat** évite deux frappes successives sur la même sortie, dès que deux sorties ou plus sont actives. | Oublier la dernière sortie. Elle redevient éligible au prochain tirage. |

Quand `RST` et `CLK` sont détectés ensemble, `RST` s’applique avant la frappe.

Avec deux sorties actives et **No repeat** activé, **Random** alterne entre les deux après le premier tirage. Désactive **No repeat** si tu veux que les poids déterminent à eux seuls la fréquence des deux voix.

- **Accueil** · Tourne pour changer de mode et clique pour entrer dans ses réglages. **Last** montre la dernière destination, **Next** la suivante, et **Gap** le dernier intervalle mesuré. Un appui d’environ 0,6 s inverse le sens de l’encodeur.
- **Réglages** · Tourne pour choisir une ligne. Clique pour modifier sa valeur, puis clique à nouveau pour valider. Maintiens et relâche pour revenir à l’accueil. Les changements s’appliquent en direct. Modifier un groupe ramène la lecture au premier groupe actif.
- Les réglages restent en mémoire pendant la session. À l’allumage, le module revient aux valeurs de départ et au mode **Groups**.

**Premier patch.** Branche un pattern de batterie sur `CLK` et trois percus sur les sorties 1 à 3. En **Groups**, tu obtiens deux coups sur la première, un sur la deuxième et trois sur la troisième. Branche un trigger de début de mesure sur `RST` pour retrouver ce départ à chaque mesure. Passe en **Switch** pour confier toute la mesure à une voix différente à chaque trigger de début de mesure.

**Installation.** Débranche l’alimentation Eurorack avant de connecter le Nano en USB. Ouvre [ARYTHMATIK_TriggerRouter.ino](ARYTHMATIK_TriggerRouter.ino) dans l’IDE Arduino avec **Adafruit GFX Library** et **Encoder** (Paul Stoffregen). Sélectionne **Arduino Nano** avec **ATmega328P** ou **ATmega328P (Old Bootloader)** selon la carte. Les sorties émettent des impulsions d’environ 3 ms. Pour des frappes rapprochées sur une même sortie, espace leurs fronts d’au moins 4 ms pour retrouver des impulsions complètes.

## English

Trigger Router distributes incoming hits across the six A‑RYTH‑MATIK outputs. Patch your trigger sequence into `CLK` and the outputs into voices, envelopes, or other trigger inputs. Each rising `CLK` edge routes a hit at its original timing.

| Mode | Routing | Rising edge on `RST` |
|---|---|---|
| **Groups** | Each output plays 0–16 consecutive hits before passing to the next output. Zero skips the output. The default loop plays `1, 1, 2, 3, 3, 3`. | Return to the first enabled group. |
| **Steps** | A loop of 1–16 destinations advances one step per hit. Choose `OUT 1–6` or `-` for a rest. The default loop plays `1, 2, 3, 4, 5, 6`. | Return to step 1. |
| **Interval** | The time since the previous hit selects the output. The default upper bounds for outputs 1–5 are 35, 70, 120, 200, and 350 ms, respectively. A gap at or above 350 ms plays output 6. The thresholds are adjustable in 5 ms increments from 5 to 1000 ms and stay in ascending order. | Forget the previous hit. The first hit after a reset, mode change, or 10 s of silence plays output 6. |
| **Switch** | All hits go to the selected output. Set the number of outputs (1–6) and use **Route** to select a starting output. | Select the next output, wrapping to the first. |
| **Random** | Draw an output on each hit. Set each weight from 0 to 16. Zero disables the output, and a higher weight makes it more likely. All six weights start at 1. **No repeat** is enabled by default and prevents consecutive hits on the same output when two or more outputs are enabled. | Forget the last output and make it eligible for the next draw. |

When `RST` and `CLK` are detected together, `RST` takes effect before the hit.

With two enabled outputs and **No repeat** on, **Random** alternates between them after the first draw. Turn **No repeat** off to let the weights alone govern how often each voice plays.

- **Home** · Turn the encoder to change modes and click to open the settings for the current mode. **Last** shows the last destination, **Next** the upcoming destination, and **Gap** the last measured interval. Hold for about 0.6 s and release to reverse the encoder direction.
- **Settings** · Turn to select a row. Click to edit its value and click again to finish. Hold and release to go back home. Changes take effect while playing. Changing a group restarts playback at the first enabled group.
- Settings last for the current session. At power-up the module restores the defaults and starts in **Groups** mode.

**Installation.** Disconnect Eurorack power before plugging the Nano into USB. Open [ARYTHMATIK_TriggerRouter.ino](ARYTHMATIK_TriggerRouter.ino) in the Arduino IDE with **Adafruit GFX Library** and **Encoder** (Paul Stoffregen) installed. Select **Arduino Nano** and **ATmega328P** or **ATmega328P (Old Bootloader)** to match the board. The outputs produce pulses of about 3 ms. Leave at least 4 ms between hits routed to the same output for full-width pulses.

```sh
arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328 ARYTHMATIK_TriggerRouter
```
