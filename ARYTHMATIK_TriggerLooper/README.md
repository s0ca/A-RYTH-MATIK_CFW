# Trigger Looper pour l’A‑RYTH‑MATIK

[Manuel français](MANUEL-FR.md) · [English manual](MANUAL-EN.md)

Six pistes de 16 pas, une par sortie. Avec une horloge en doubles croches, la boucle dure une mesure en 4/4.

## Choisir l’horloge

- **EXT** est le mode au démarrage. Branche l’horloge sur `CLK`. Le premier front montant joue le pas 1, puis chaque front avance d’un pas.
- En mode `PLAY`, maintiens l’encodeur enfoncé et tourne-le vers la droite pour ouvrir le menu caché. Relâche, puis clique sur **Source** pour basculer entre **EXT** et **INT**. L’horloge interne démarre à **120 BPM**, avec quatre pas par temps. Les signaux reçus sur `CLK` sont ignorés en mode **INT**. Si la boucle tournait déjà, le changement de source conserve la position et la lecture reprend au pas suivant. La LED d’horloge suit la source choisie.
- Dans le menu, clique sur **Tempo**, tourne pour régler de **40 à 240 BPM**, puis clique pour valider. Sélectionne **Retour** pour retrouver les pistes. Le BPM est conservé jusqu’à l’extinction.
- **Stop** coupe les six sorties et remet la tête de lecture au début. **Start** rejoue le pas 1 immédiatement en **INT**, ou au prochain front montant sur `CLK` en **EXT**. Depuis l’écran `STOP`, le même geste permet de rouvrir le menu.

## Enregistrer

1. Tourne l’encodeur pour choisir la piste. L’OLED indique la piste avec `>`.
2. Clique sur l’encodeur pour armer la piste. L’écran affiche `ARM`. Une nouvelle pression avant le début de la prise annule l’armement si tu la relâches avant le pas 1.
3. Au prochain pas 1, l’écran affiche `REC`. Tape sur l’encodeur, envoie des triggers 0–5 V dans `RST`, ou combine les deux. Tu peux aussi armer avant de démarrer l’horloge.
4. Au pas 1 suivant, les nouvelles frappes rejoignent le motif et deviennent audibles. Les six pistes continuent de jouer leurs motifs existants pendant la prise. Tu peux réarmer une piste pour lui ajouter des frappes.

L’écran montre les frappes de la prise avec des cases évidées et les pas enregistrés avec des cases pleines.

La quantification estime le pas le plus proche à partir du dernier intervalle de l’horloge active. Une frappe dans la première moitié rejoint le pas courant, et une frappe dans la seconde moitié rejoint le suivant. Sans intervalle mesuré, elle rejoint le pas courant. Plusieurs frappes sur le même pas donnent un seul trigger. En mode externe, utilise des fronts espacés d’au moins 12 ms pour laisser les sorties redescendre entre deux impulsions d’environ 10 ms.

### Overdub continu

1. Sur la piste choisie, maintiens l’encodeur environ une seconde puis relâche. L’écran affiche `ARM+`. La prise commence au prochain pas 1, avec l’indication `DUB`.
2. Tape sur l’encodeur ou envoie des triggers dans `RST` sur autant de tours que tu veux. Les nouveaux pas s’ajoutent au motif et deviennent audibles quand la tête de lecture les atteint.
3. Maintiens à nouveau l’encodeur environ une seconde puis relâche pour terminer la prise et la sauvegarder. La lecture continue à la même position.

Pour revenir sur le dernier overdub qui a ajouté des frappes, ouvre le menu caché et clique sur **Annuler overdub**. L’écran indique le pattern et la piste concernés. La commande retire les pas ajoutés lors de cette prise et laisse en place le motif de départ ainsi que les pas retravaillés depuis. La boucle résultante est sauvegardée en EEPROM. L’historique d’annulation contient une seule prise et repart à vide au rallumage.

## Patterns A/B et fills

- Dans le menu caché, ouvre **Patterns A/B**, puis clique sur **Jouer A** ou **Jouer B**. Le passage se fait au prochain pas 1. Si l’horloge attend son premier front ou si le transport est arrêté, le choix prend effet immédiatement. L’écran indique le pattern en attente.
- Pour créer une variation, sélectionne **Copier A>B** ou **Copier B>A**, puis maintiens l’encodeur environ une seconde et relâche. La copie remplace les six pistes et les ratchets du pattern de destination. Tu peux ensuite modifier seulement le charley ou la caisse claire et conserver le même kick dans les deux patterns.
- En lecture, envoie un trigger sur `RST` pour jouer l’autre pattern pendant un seul tour, à partir du prochain pas 1. L’écran affiche `FILL+` en attente puis `FILL` pendant la variation. Un pattern de variation vide ne déclenche pas de fill. Les triggers reçus pendant le fill sont ignorés jusqu’au retour du pattern principal.
- En prise, `RST` enregistre les frappes. Armer une prise annule le fill en attente et tout changement A/B en attente. Entrer dans l’éditeur conserve également le pattern que tu as sélectionné pour le modifier.

### Patch de test A/B et fill via RST

Règle l’horloge sur **INT à 120 BPM**. Patche `OUT 1` vers un kick, `OUT 2` vers une caisse claire ou un clap, et `OUT 3` vers un charley fermé. Branche une source de triggers manuels sur `RST`.

Programme le pattern A, puis utilise **Patterns A/B → Copier A>B**. Passe sur B pour ajouter la variation. Les numéros du tableau correspondent aux pas 1 à 16 de l’éditeur.

| Voix | Pattern A | Variation B |
|---|---|---|
| Kick | 1, 5, 9, 13 | Garde les mêmes pas |
| Caisse claire | 5, 13 | Ajoute les pas 14 et 16 |
| Charley | 3, 7, 11, 15 | Règle le pas 15 sur **4 coups, 50 %, Accélérée** |

1. **Fill d’un tour.** Reviens sur A. En `PLAY`, envoie un trigger sur `RST` vers le pas 8. L’écran affiche `FILL+`, puis `B FILL` au pas 1 suivant. La caisse claire et le roulement jouent la variation pendant un seul tour, puis A reprend.
2. **Passage permanent.** Toujours sur A, sélectionne **Jouer B** au milieu d’un tour. Le module finit le tour de A, passe à B au pas 1 et y reste. Le roulement revient à chaque mesure.

## Mutes en live

1. Depuis l’écran principal en `PLAY`, maintiens l’encodeur enfoncé et tourne d’un cran vers la gauche. Relâche pour utiliser l’écran `MUTE`.
2. Tourne pour choisir une piste et clique pour la couper ou la rétablir. Un numéro en vidéo inverse indique une piste muette. La coupure est immédiate, même pendant un ratchet. La piste rétablie rejoue dès son prochain pas actif.
3. Maintiens l’encodeur environ une seconde puis relâche pour revenir à l’écran principal.

Un mute agit sur la sortie correspondante dans les deux patterns, y compris pendant un fill. Les mutes restent actifs en quittant l’écran `MUTE` et repartent à zéro à l’allumage. Les pas et leurs ratchets restent enregistrés dans les patterns.

## Placer des pas à la main

1. Sélectionne une piste sur l’écran principal. Ouvre le menu caché en maintenant l’encodeur enfoncé et en le tournant vers la droite, puis choisis **Editer piste N**.
2. Tourne l’encodeur pour déplacer le cadre sur les 16 pas. Clique pour activer ou désactiver le pas encadré. Les pas actifs sont pleins.
3. Maintiens l’encodeur environ une seconde puis relâche pour quitter et sauvegarder tes modifications.

Tu peux éditer avec l’horloge arrêtée ou sans rien brancher sur `CLK` ni `RST`. Si la boucle tourne, chaque pas modifié est pris en compte au prochain passage. Pour modifier une autre piste, sélectionne-la sur l’écran principal avant de rouvrir l’éditeur.

## Programmer des ratchets

1. Dans l’éditeur, place le cadre sur le pas voulu. Maintiens l’encodeur enfoncé et tourne-le pour ouvrir les réglages du pas.
2. Relâche et tourne pour choisir **1 à 16 coups**. Clique pour passer à **Étalement**, puis choisis **25, 50, 75 ou 100 %** de la durée du pas. Un pourcentage plus petit resserre le roulement.
3. Clique pour sélectionner la **courbe**. Tourne dans un sens pour **Régulière**, dans l’autre pour **Accélérée**. En accéléré, les intervalles raccourcissent au fil du roulement. Avec deux coups, il n’y a qu’un seul intervalle et les deux courbes sont identiques.
4. Clique pour revenir à la grille. Active le pas s’il est vide. Un appui d’environ une seconde, suivi du relâchement, quitte l’éditeur et sauvegarde les réglages avec les six pistes.

Le premier coup suit le début du pas. En **EXT**, le module se base sur le dernier intervalle mesuré et joue un seul coup tant qu’il n’a reçu qu’un front. Un front anticipé interrompt le roulement précédent. Lorsqu’une fenêtre est trop courte pour espacer tous les coups d’au moins 0,75 ms, le module réduit le nombre joué.

## Effacer les patterns

- **Une piste**. Sélectionne-la sur l’écran principal, maintiens l’encodeur au moins deux secondes, puis relâche.
- **Les six pistes du pattern actif**. Dans le menu caché, sélectionne **Effacer A (2 s)** ou **Effacer B (2 s)**, maintiens l’encodeur au moins deux secondes, puis relâche. Les effacements sont sauvegardés automatiquement en EEPROM.

## Sauvegarde automatique

Chaque pattern est sauvegardé séparément en EEPROM, avec ses six pistes et ses ratchets. Une prise terminée, la sortie de l’éditeur, une copie ou un effacement enregistrent le pattern concerné. Au démarrage, le module recharge A et B et attend le premier front `CLK` pour jouer le pas 1 de A. Les sauvegardes des versions précédentes sont relues dans A. Si l’alimentation est coupée pendant l’écriture, le module peut reprendre la sauvegarde précédente.

## Compiler et téléverser

Ouvre `ARYTHMATIK_TriggerLooper.ino` dans l’IDE Arduino et sélectionne **Arduino Nano**, processeur **ATmega328P** ou **ATmega328P (Old Bootloader)** selon ton Nano. Installe **Adafruit GFX Library** et **Encoder** (Paul Stoffregen) avec le gestionnaire de bibliothèques. Le pilote de l’OLED SSD1306 est inclus dans le sketch. Le brochage correspond à l’orientation standard de la façade. La variante LGT8F328P reste à valider.

```sh
arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328 ARYTHMATIK_TriggerLooper
```

Dans le menu caché, clique sur **Encodeur normal** ou **Encodeur inverse** pour basculer le sens. Le changement est immédiat et sauvegardé en EEPROM. Si le sens est inversé avant le réglage, ouvre le menu en maintenant l’encodeur enfoncé et en tournant d’un cran à gauche.

Débranche l’alimentation Eurorack avant de connecter le Nano en USB, comme indiqué par [Modulove](https://dl.modulove.de/module/arythmatik/). Le brochage est celui du [firmware de diagnostic Modulove](https://github.com/modulove/A-RYTH-MATIK/blob/main/Firmware/ARYTHMATIK_DEBUG/ARYTHMATIK_DEBUG.ino).

## Idée en réserve

Préécoute facultative des frappes, à reconsidérer si des utilisateurs la demandent.
