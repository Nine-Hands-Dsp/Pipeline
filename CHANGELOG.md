# Changelog Pipeline

## 1.11.1 (25 déc. 2026)
- Une taille de fenêtre changée à la main (menu Plugin Size ou coin tiré à la souris) vaut tant que la session est ouverte, même si la fenêtre est fermée puis rouverte. Elle n'est plus enregistrée : à la réouverture du projet, la fenêtre est à la taille par défaut.

## 1.11.0 (25 déc. 2026)
- La fenêtre s'ouvre tout de suite à la bonne taille : la taille par défaut choisie, jamais une autre avant.
- Une taille changée dans une fenêtre (menu Plugin Size ou coin tiré à la souris) est gardée, à la taille exacte, et enregistrée avec le projet.
- Default Size : une taille par défaut pour ce plugin (This Plugin) ou pour tous les plugins NINE HANDS | DSP (All My Plugins). Le dernier choix gagne : il s'applique à toutes les fenêtres, dans tous les projets.
- Un preset rappelé ou une annulation ne change jamais la taille d'une fenêtre.

## 1.10.0 (25 déc. 2026)
- Nouveaux potards RATE, DEPTH et MODE : chapeau, moletage, repère et ombre tournent ensemble, nets à toutes les tailles.
- Éclairage réaliste du moletage : ses reflets restent du côté de la lumière (en haut à gauche) pendant que le potard tourne.
- Son plus propre avec un signal d'entrée chaud : le traité ne se colore plus au-dessus de -6 dBFS, seules les crêtes qui dépasseraient 0 dBFS sont arrondies.
- Moins de charge processeur, surtout en modes Env D, Env R et Env P.
- Footswitch MIDI : bascule marche / arrêt à chaque appui par défaut ; le mode à accrochage (127 = marche / 0 = arrêt) se choisit par clic droit > MIDI.
- Noms des réglages avec une majuscule à chaque mot (Footswitch Hold = Momentary, Toggle Each Press…).
- Presets d'usine renommés : Smooth Sine, Haunting Ramp, Shoegaze Dive.
- Compilation locale plus fiable : JUCE téléchargé en archive, scripts build_windows.bat et build_macos.sh fournis.

## 1.9.0 (25 déc. 2026)
- Presets dans un dossier : Load User Preset, Save User Preset et Preset Folder (clic sur la barre de presets ou clic droit) enregistrent et chargent autant de presets que voulu dans le dossier choisi, sous-dossiers compris. Un dossier par pédale, ou un seul pour toutes les pédales.
- Les anciens presets User 1 à 9 sont repris automatiquement dans ce dossier.
- Barre de presets : les flèches ◀ ▶ restent toujours affichées, même pendant un réglage, et parcourent les presets d'usine puis ceux du dossier.
- Le menu des presets s'ouvre centré sur la barre.
- L'écran des presets n'est plus jamais vide : le nom du preset reste affiché, suivi de « * » dès qu'un réglage a changé.
- Taille par défaut de la fenêtre : elle est gardée dans tous les cas (projet rouvert, chaîne ou preset rappelé), et les fenêtres déjà ouvertes la suivent.
- Menus communs avec une majuscule à chaque mot.

## 1.8.1 (20 déc. 2026)
- Nom de fabricant « Nine Hands DSP » au lieu de « NINE HANDS | DSP » : REAPER range désormais le plugin dans le dossier « Nine Hands DSP » (il coupait l'ancien nom au « | » et affichait « NINE HANDS »). Les projets existants retrouvent le plugin normalement.

