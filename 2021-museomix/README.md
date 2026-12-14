# Museomix 2021 — Archimix

🇬🇧 Project made by the **Archimix** team during the **Museomix 2021** hackathon at the [Espace de l'Art Concret](https://www.espacedelartconcret.fr/index.php/fr/evenement/museomix-2021) (Mouans-Sartoux, Museomix Azur, 2021).

🇫🇷 Projet réalisé par l'équipe **Archimix** pendant le hackathon **Museomix 2021** à l'[Espace de l'Art Concret](https://www.espacedelartconcret.fr/index.php/fr/evenement/museomix-2021) (Mouans-Sartoux, Museomix Azur, 2021).

## Concept

🇬🇧 The museum is housed in a former castle. The idea was to mix its past and its present: photos of rooms closed to the public were used to rebuild them in 3D, and projectors show visitors each room as it used to look, directly in the room itself.

🇫🇷 Le musée est installé dans un ancien château. L'idée était de mélanger son passé et son présent : des photos de salles inaccessibles au public ont servi à les reconstituer en 3D, et des projecteurs montrent aux visiteurs l'ancienne apparence de chaque salle, directement dans la salle correspondante.

## How it works / Fonctionnement

- 🇬🇧 Each projector is driven by a Raspberry Pi. [`ProjectionVideo.py`](ProjectionVideo.py) starts the video in VLC (fullscreen, looped) at the start of the next minute, so that every Raspberry Pi starts at the same time and the projections stay in sync.
- 🇫🇷 Chaque projecteur est piloté par un Raspberry Pi. [`ProjectionVideo.py`](ProjectionVideo.py) lance la vidéo dans VLC (plein écran, en boucle) au début de la minute suivante : tous les Raspberry Pi démarrent en même temps et les projections restent synchronisées.

```sh
pip install apscheduler
python3 ProjectionVideo.py   # replace NameOfTheFile.mp4 with the video to project
```

## Videos / Vidéos

- [Escalier / Staircase](https://www.youtube.com/watch?v=PwWfGdvr6NI)
- [Plafond / Ceiling](https://www.youtube.com/watch?v=vfvvTkGQxo0)

## Team / Équipe

Archimix: [@AlexandreDFM](https://github.com/AlexandreDFM), [@QuentinBriand](https://github.com/QuentinBriand) (Techdivers).
