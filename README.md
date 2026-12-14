# Hackathons

Projects made during hackathons, game jams and coding contests, sorted by year.

| Year | Event | Project | Stack | Folder |
|---|---|---|---|---|
| 2021 | Museomix 2021 — Musée d'Art Concret, Mouans-Sartoux | **Archimix**: video projections mixing the museum's present with its past as a castle | Python, Raspberry Pi | [`2021-museomix/`](2021-museomix/) |
| 2023 | Epitech Game Jam | **TheGame** (team Tux-Inc) | C++ | [`2023-thegame/`](2023-thegame/) (submodule) |
| 2024 | Spring Jam | **SpringJam**: a jam about the moms (team Tux-Inc) | Godot, GDScript | [`2024-springjam/`](2024-springjam/) (submodule) |
| 2024 | GIF 2024 Global Innovator Hackathon — Daegu (🥇 first place) | **Eumag**: a cappella voice platform | TypeScript | [`2024-gif/`](2024-gif/) (submodule) |
| 2025 | Hackathon | **La Driftance**: arcade horror drift game in a haunted funfair | Unity, C# | [`2025-ladriftance/`](2025-ladriftance/) (submodule) |
| 2026 | Coding contest | **CodeContest**: competitive programming solutions | C, C++, Haskell | [`2026-codecontest/`](2026-codecontest/) |

## Organisation

- Folders without a submodule were imported **with their full git history** from their former repositories (`AlexandreDFM/Museomix-2021-Mouans-Sartoux`, `AlexandreDFM/CodeContest`).
- `2023-thegame/`, `2024-springjam/`, `2024-gif/` and `2025-ladriftance/` are git submodules pointing to their own repositories:

```sh
git clone --recurse-submodules https://github.com/AlexandreDFM/Hackathons.git
# or, in an existing clone
git submodule update --init
```

`2024-springjam/` and `2025-ladriftance/` point to private repositories: they are only available with access to them.

## License

MIT — see [LICENSE](LICENSE). It covers the folders imported into this repository (`2021-museomix/`, `2026-codecontest/`); each submodule keeps the license of its own repository.
