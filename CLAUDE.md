# CLAUDE.md : Workshop PCB + casing (Robopoly)

Fichier de suivi du projet. À lire en début de session et à tenir à jour (section « Journal » et « Décisions ») à chaque avancée.

## Conventions de travail

* Langue : tout en français (docs, commentaires, supports du workshop).
* Rédaction : pas de tirets comme ponctuation dans les phrases ; utiliser virgules, points ou deux points. Listes à puces avec `*`.
* Dates au format JJ.MM.AAAA.
* Public cible : débutants complets. Toute nouvelle étape doit être faisable sans connaissance préalable en électronique, KiCad ou CAO 3D.
* Ne pas committer ni pousser sans demande explicite d'Arthur.

## Contexte : Robopoly

* Association d'étudiants et makerspace de l'EPFL (Lausanne). Mission : rendre l'électronique et la robotique pratiques accessibles, avec un coût d'entrée bas.
* Local ouvert à tous ; permanence le lundi soir pour aide et conseils. Comité renouvelé chaque année.
* Activités : démonstrations hebdomadaires (kits, imprimantes 3D), workshops (soudure, impression 3D, électronique, programmation de microcontrôleurs, batteries), Grand concours annuel, journées pour gymnasiens, stands externes (AI for Good, Evian Robot Festival, avec Mobsya).
* Pôle R&D : lance les projets membres en 2026 (Robert Cyro II, recycleuse de PLA, pick and place maison). Ce workshop s'inscrit dans cette dynamique.
* Contact : comite@robopoly.ch, robopoly@epfl.ch.

### Kits et workshops existants (références à réutiliser)

* **PRisme** (CHF 20) : robot autonome suiveur de ligne, kit d'introduction historique.
* **Kit ESP32 arrosage / Kit Botanique** (CHF 25) : capteurs et pompes. Repo [robopoly/Kit-Botanique](https://github.com/robopoly/Kit-Botanique) en **KiCad**, contient une empreinte `robopoly_logo.kicad_mod` (logo pour la sérigraphie) et une librairie de symboles Eurocircuits.
* **JIG** : bras robotique à servos, pièces STL imprimées. Repo [robopoly/JIG](https://github.com/robopoly/JIG).
* **Macropad** : 9 touches, encodeur, 4 LED RGB, écran OLED, ATmega32U4, firmware QMK/Vial, Gerbers et boîtier dans `cad/`. Repo [robopoly/Macropad](https://github.com/robopoly/Macropad). Workshop du 01.05.2025 (17h30 à 20h00, DLLEL 1 50, inscription Google Form) : les participants soudaient et repartaient avec leur clavier, **sans phase de conception**. C'est le format le plus proche du nôtre ; notre workshop ajoute la conception PCB et boîtier.
* Autres repos utiles : [kicad-logo](https://github.com/robopoly/kicad-logo), [FlatCAM_config](https://github.com/robopoly/FlatCAM_config) (configuration pour fraiser des PCB, donc une fabrication locale a déjà été pratiquée), [PDF_Stock](https://github.com/robopoly/PDF_Stock) (stock officiel de composants de l'association).
* Licence habituelle des kits Robopoly : CC BY NC SA 4.0. À reprendre pour ce repo.

## Objectif du workshop

Les membres viennent, **recréent dans KiCad un PCB défini à l'avance**, **soudent ce même PCB à partir de cartes précommandées**, **dessinent son boîtier dans Fusion**, l'impriment en 3D, puis **assemblent le tout et repartent avec**.

Principe clé : le PCB est **figé avant le workshop**. La version KiCad faite par les participants est un exercice d'apprentissage ; la carte qu'ils soudent est la carte de référence, commandée en avance en quantité suffisante. Ainsi, aucune attente de fabrication pendant le workshop et aucun risque qu'une erreur de routage empêche un participant de repartir avec un objet fonctionnel.

Format : **3 séances sur 3 jours consécutifs**. La **présence à toutes les séances est obligatoire** (à indiquer clairement à l'inscription).

Critères de réussite :
* Un débutant total recrée le PCB et dessine son boîtier sans rester bloqué.
* Chaque participant repart avec un objet fonctionnel et « à lui ». La personnalisation se fait sur le **boîtier** (forme, gravure, texte en relief), puisque le PCB physique est identique pour tous et que tous les boîtiers sont imprimés dans la même couleur.
* Le workshop est rejouable par d'autres membres du comité avec les supports du repo.

## Principes de simplification

* **PCB de référence** : peu de composants (idéalement moins de 15), composants traversants (THT) et **gros CMS** (passifs en 1206 ou plus gros, SOIC, SOT23, LED 5050, boutons 6 × 6 mm) ; composants plus fins (USB C 16 broches, 0805 et plus petit, QFN) préassemblés par le fabricant, alimentation simple (pile CR2032 ou USB C), pas de firmware à écrire par les participants (circuit analogique ou microcontrôleur préprogrammé). Routage assez simple pour être refait par un débutant en une séance (une ou deux faces, peu de croisements).
* **KiCad** : fournir un projet de départ avec librairies déjà configurées, contour de carte et trous de fixation déjà placés aux mêmes positions que la carte de référence, schéma partiellement prérempli selon le temps disponible. Les participants complètent le schéma, placent, routent et passent le DRC. Le résultat est comparé à la carte de référence.
* **Fusion** : les participants partent du **STEP de la carte de référence** (pas de leur propre export), pour que le boîtier corresponde à la carte réellement soudée. Boîtier simple en deux parties (fond + couvercle) avec quelques opérations de base (esquisse, extrusion, coque, congé, perçage). Fichier de départ avec le PCB déjà importé et les paramètres (épaisseur de paroi, jeu, diamètre des vis) en variables utilisateur.
* **Impression 3D** : le local dispose de **6 imprimantes**. Tous les boîtiers sont imprimés **dans la même couleur**, ce qui permet de regrouper plusieurs boîtiers par plateau sans changer de filament. Avec un PCB petit, toutes les impressions tiennent entre la fin du jour 2 et le début du jour 3. Pièces imprimables sans supports.
  * Règle de dimensionnement : nombre de participants ≤ 6 × (boîtiers par plateau) × (plateaux enchaînables entre le jour 2 et le jour 3). À vérifier avec le temps d'impression réel du boîtier de référence.
  * Prévoir une personne du comité pour lancer et surveiller les impressions le soir du jour 2, et relancer un plateau en cas d'échec.

## Déroulé envisagé (à valider)

### Avant le workshop
* Concevoir et valider le PCB de référence (prototype soudé et testé).
* Commander les PCB et les composants pour tous les participants, plus une marge (casse, erreurs de soudure).
* Préparer les projets de départ KiCad et Fusion, le STEP de référence, les supports et la checklist d'installation à envoyer aux participants.

### Les 3 jours (format retenu)
1. **Jour 1 : PCB dans KiCad** (env. 2h30). Introduction, explication du circuit, schéma, placement, routage, DRC. Comparaison avec la carte de référence.
2. **Jour 2 : soudure puis boîtier** (env. 3h). Soudure et test de la carte précommandée, puis dessin du boîtier dans Fusion à partir du STEP de référence, export STL et vérification rapide de chaque fichier par un encadrant. **Impressions lancées en fin de séance sur les 6 imprimantes et pendant la nuit.**
3. **Jour 3 : assemblage** (env. 1h30). Récupération des impressions, finitions, montage de la carte dans le boîtier, test final. Chacun repart avec son objet.

## Questions ouvertes

* Quel circuit ? Les options sont détaillées dans [`PROJETS.md`](PROJETS.md) (10 projets : clignotant 555, chenillard, contrôleur de bande ARGB, lampe à anneau ARGB, dé, mini console de jeu, Simon, minuteur Pomodoro, Atari Punk Console, lampe ARGB extensible). **À discuter avec le comité.**
* Avec ou sans microcontrôleur (penchant actuel : ATtiny85 préprogrammé).
* Fabricant pour la précommande (JLCPCB, PCBWay, Eurocircuits, partenaire déjà présent dans le Kit Botanique) : délai, coût, couleur du masque, marge de quantité.
* Capacité d'impression : temps d'impression d'un boîtier et nombre de boîtiers par plateau, pour en déduire le nombre maximum de participants avec les 6 imprimantes. Couleur de filament commune à choisir.
* Version de KiCad à figer pour le workshop (dernière version stable) et licence Fusion (licence éducation ou personnelle) : installation par les participants avant le jour 1.
* Nombre de participants (le workshop Macropad était limité à 20) et nombre d'encadrants (soudure surtout).
* Budget par participant, prix d'inscription, financement par l'association.
* Dates (3 jours consécutifs), salle avec postes de soudure, communication (Memento EPFL, réseaux sociaux, annonces du pôle R&D).

## Organisation du repo (proposée)

```
Workshop_PCB/
  CLAUDE.md          suivi du projet (ce fichier)
  PROJETS.md         10 projets possibles pour le PCB, à présenter au comité
  README.md          présentation publique du workshop
  hardware/          projet KiCad de référence (solution complète)
  template_kicad/    projet modèle distribué aux participants
  casing/            fichiers Fusion (.f3d), STEP et STL de référence
  docs/              supports : slides, guide pas à pas, checklist d'installation
  bom/               liste de composants et commandes
```

## Carte pilote v2 : brochage, test et firmware

Projet KiCad : `hardware/KiCad/Workshop_PCB_simple/` (fichiers de fabrication dans `production/`). Cartes reçues et soudées le 17.11.2026, support DIP 8 soudé à la place de U1, **ATtiny85 pas encore en main**.

### Brochage du support U1 (ATtiny85, DIP 8)

| Broche | Port ATtiny85 | Réseau | Relié à |
|--------|---------------|--------|---------|
| 1 | PB5 (RESET) | aucun | rien |
| 2 | PB3 | bouton | SW1 vers GND, pull up externe R2 (10 kΩ) vers +5V |
| 3 | PB4 | aucun | rien |
| 4 | GND | GND | masse |
| 5 | PB0 | LED_OUT | DIN de la LED D1 (WS2812B) |
| 6 | PB1 | aucun | rien |
| 7 | PB2 | aucun | rien |
| 8 | VCC | +5V | jack J2, C1, C2 |

Chaîne de données : PB0 vers DIN de D1, puis DOUT de D1 vers R1 (330 Ω), puis broche 2 du JST J1 (données de la bande externe). J1 : broche 1 +5V, broche 2 données, broche 3 GND. Le bouton lit `LOW` quand on appuie.

Repérage du support : broche 1 à côté de l'encoche, 1 à 4 d'un côté, puis 5 à 8 en remontant de l'autre côté (la 5 est en face de la 4).

### Test de la carte sans microcontrôleur

* Jack 5 V branché, support vide : mesurer environ 5 V entre la broche 8 et la broche 4. Si le bloc chauffe ou si la tension s'effondre, chercher un court circuit.
* Broche 2 : 5 V au repos, 0 V bouton appuyé.
* Continuité entre la broche 5 et DIN de D1, puis entre DOUT de D1 et la broche 2 de J1 (à travers R1).

### Test avec un Arduino Nano (en attendant l'ATtiny85)

Fils Dupont mâles plantés directement dans le support (pas besoin de souder ; sur un support tulipe, enfoncer doucement ou passer par une barrette mâle).

| Arduino Nano | Support U1 | Rôle |
|--------------|------------|------|
| GND | broche 4 | masse commune |
| D6 | broche 5 | données LED |
| D2 | broche 2 | bouton |
| 5V | broche 8 | **seulement sans le jack** (voir ci dessous) |

Alimentation :
* **Avec la bande externe** : carte alimentée par le jack 5 V, Nano par son USB. Relier seulement les GND. **Ne pas relier le 5V du Nano à la broche 8**, sinon les deux alimentations sont en parallèle.
* **Sans la bande, LED D1 seule** : jack débranché, 5V du Nano vers la broche 8. L'USB ne suffit pas pour une bande.

Ne pas utiliser D0 et D1 du Nano (liaison série du téléversement).

### Notes pour le firmware

* Code de test Arduino : dossier `Test_code_arduino/`, écrit avec Claude Code dans VS Code.
* Bibliothèque : Adafruit NeoPixel, format `NEO_GRB + NEO_KHZ800`.
* Nano : LED sur D6, bouton sur D2. ATtiny85 (ATTinyCore) : LED sur PB0 (pin Arduino 0), bouton sur PB3 (pin Arduino 3). Prévoir des `#define` pour passer de l'un à l'autre sans changer le reste du code.
* Bouton en `INPUT` (la pull up R2 est déjà sur la carte), actif à `LOW`, avec un anti rebond logiciel.
* Nombre de LED : 1 (D1) plus la bande externe (hypothèse de dimensionnement : 30 LED, 2 A maximum avec le bloc secteur). Limiter la luminosité par défaut.

### ATtiny85 : approvisionnement et programmation

* Référence à commander : **ATtiny85-20PU** (DIP 8). Les versions SU (SOIC) et MU (QFN) ne rentrent pas dans le support. ATtiny25 et ATtiny45 en DIP 8 ont le même brochage (seule la mémoire change).
* Composants vérifiés dans le stock de Robopoly le 17.11.2026, aucun utilisable : 6N138, HCPL 2530, LM311N, REF102BP, NE555P, série LMxxx, UA9637ACP, CLC111, PROM 256K, UA741N, puces Analog Devices marquées T714 et T710, P9036 (non identifié), PIC16C620A et PIC16F84A (DIP 18, ne rentrent pas dans le support).
* Commander les ATtiny85 pour tous les participants d'un coup, avec une marge.
* Programmation hors carte (pas de connecteur ISP sur la v2) : Arduino Uno en « Arduino as ISP » avec l'ATtiny85 sur une breadboard, ou programmateur USBasp avec adaptateur DIP 8.
* Une puce neuve tourne à 1 MHz (fusible CKDIV8), trop lent pour les WS2812B. Dans l'IDE Arduino avec ATTinyCore : choisir « 8 MHz internal », lancer une fois « Burn Bootloader » pour régler les fusibles, puis téléverser.

## Décisions

| Date | Décision |
|------|----------|
| 15.10.2026 | Outils : KiCad pour le PCB, Fusion pour le boîtier. Public : débutants. |
| 15.10.2026 | PCB figé avant le workshop. Les participants le recréent dans KiCad comme exercice, mais soudent des PCB de référence précommandés. |
| 15.10.2026 | Format : 3 séances sur 3 jours consécutifs (KiCad / soudure + Fusion / assemblage), présence obligatoire à toutes les séances. |
| 15.10.2026 | Composants autorisés : traversants et gros CMS (SOIC, SOT23, 5050). Les composants fins sont préassemblés. |
| 16.10.2026 | Tous les passifs CMS en 1206 (ou plus gros), empreintes KiCad « HandSolder ». |
| 17.10.2026 | Pilote du projet 10 simplifié (v2) : 1 LED, alimentation jack 5 V, 1 bouton, suppression du fusible, de l'USB C et des composants non indispensables. |
| 15.10.2026 | Impression sur les 6 imprimantes du local, boîtiers tous de la même couleur, PCB petit pour que tout s'imprime entre le jour 2 et le jour 3. |
| 15.10.2026 | Le boîtier est dessiné à partir du STEP de la carte de référence et imprimé en 3D pendant le workshop. |

## Journal

* **15.10.2026** : création du repo et de ce fichier de suivi. Recherche de contexte sur Robopoly (site EPFL, GitHub). Identification des kits existants réutilisables (Macropad, Kit Botanique, logo KiCad).
* **15.10.2026** : format précisé : PCB figé et précommandé, recréé dans KiCad pendant le workshop, soudure des cartes précommandées, boîtier Fusion imprimé en 3D, sur 2 à 3 jours consécutifs.
* **15.10.2026** : format 3 jours retenu. Impression sur les 6 imprimantes du local, boîtiers d'une seule couleur.
* **15.10.2026** : création de `PROJETS.md` listant 5 projets possibles, à présenter au comité. Gros CMS autorisés en plus du traversant.
* **16.10.2026** : `PROJETS.md` élargi puis filtré par Arthur : 9 projets retenus pour la présentation au comité (4 lumière, 4 jeux et bureau, Atari Punk Console). Idées écartées listées en fin de fichier.
* **16.10.2026** : ajout du projet 10 « lampe ARGB extensible » (anneau WS2812B sur le PCB + connecteur pour bande externe chaînée). Arthur en réalise un prototype KiCad pour la présentation au comité.
* **16.10.2026** : projet 10 réduit à 4 LED WS2812B soudées à la main sur le PCB (12 jugées trop nombreuses), la bande externe apportant le reste de la lumière.
* **16.10.2026** : connecteur ISP (J3) retiré du PCB pilote du projet 10 ; programmation de l'ATtiny85 hors carte via le support DIP. À rajouter éventuellement lors de la conception finale.
* **16.10.2026** : tous les passifs CMS passés en 1206 pour faciliter la soudure par des débutants.
* **16.10.2026** : schéma et routage du pilote v1 du projet 10 terminés (4 LED, USB C, 2 boutons, 0 erreur DRC/ERC). Revue : USB C en retrait du bord, plans sans rayons thermiques, pas de trous de fixation, JST vertical au milieu des LED.
* **17.10.2026** : pilote v1 jugé trop complexe (trop de connexions). Définition d'une v2 minimale : 1 LED, jack 5 V, 1 bouton, 8 composants, 5 réseaux.
* **05.11.2026** : pull-up externe R2 (10 kΩ) ajoutée sur le bouton du pilote v2. Courant maximal estimé à 2 A (limite du bloc secteur, hypothèse de 30 LED de bande à 60 mA). Pistes +5V de 1 mm et plan de masse vérifiés en IPC-2221 pour du cuivre de 35 µm : conformes.
* **17.11.2026** : PCB pilote v2 reçus et soudés, support DIP 8 à la place de l'ATtiny85 (pas encore en main). Aucun composant du stock Robopoly ne peut le remplacer. Brochage du support et câblage de test avec un Arduino Nano documentés dans « Carte pilote v2 ». Code de test à écrire dans `Test_code_arduino/`.
* **17.11.2026** : code de test `Test_code_arduino/Test_code_arduino.ino` écrit : séquence rouge, vert, bleu au démarrage, puis 5 modes changés par le bouton (test des couleurs, arc en ciel, chenillard, respiration, éteint), luminosité 40/255, 31 LED (D1 + 30 de bande). Compilé sans erreur pour le Nano (6,5 ko), pas encore testé sur la carte. Broches choisies automatiquement pour l'ATtiny85 (non compilé, ATTinyCore pas installé).
* **27.11.2026** : `README.md` rédigé (présentation publique : principe, déroulé sur 3 jours, carte pilote v2 et sa BOM, code de test, organisation du repo, licence CC BY NC SA 4.0).
* **27.11.2026** : `LICENSE.txt` ajouté, copie identique de celui des repos Macropad, Kit Botanique et JIG (CC BY NC SA 4.0).

## Prochaines étapes

* [x] Arthur : prototype KiCad v1 du projet 10 (4 LED, USB C) routé, 0 erreur DRC/ERC, jugé trop complexe pour des débutants.
* [ ] Arthur : prototype KiCad v2 simplifié du projet 10 (1 LED, jack 5 V) pour la présentation au comité.
* [ ] Arthur : tester la carte pilote v2 sans microcontrôleur, puis avec l'Arduino Nano (LED, bande, bouton).
* [ ] Commander des ATtiny85-20PU et un moyen de les programmer (Arduino as ISP ou USBasp), puis valider le firmware sur la carte.
* [ ] Présenter `PROJETS.md` au comité et choisir le circuit du workshop.
* [ ] Réaliser le PCB de référence complet dans `hardware/`, puis le faire fabriquer, le souder et le tester (prototype).
* [ ] Dessiner le boîtier de référence dans Fusion, mesurer son temps d'impression et le nombre de boîtiers par plateau.
* [ ] En déduire le nombre de places (capacité d'impression, encadrants) et le budget.
* [ ] Commander les PCB et les composants pour tous les participants (avec marge), en tenant compte du délai de livraison.
* [ ] Préparer les projets de départ dans `template_kicad/` et `casing/`.
* [ ] Rédiger le guide pas à pas, les slides et la checklist d'installation (KiCad, Fusion).
* [ ] Faire un test à blanc avec un ou deux membres débutants.
* [ ] Fixer les dates (3 jours consécutifs), la salle, le prix, et lancer la communication en précisant la présence obligatoire.
