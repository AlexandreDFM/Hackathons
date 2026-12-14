# Hackathons

Projects made during hackathons, game jams and coding contests, sorted by year.

## Gallery

<table>
<tr>
<td align="center" width="50%"><a href="https://www.youtube.com/watch?v=PwWfGdvr6NI"><img src="https://img.youtube.com/vi/PwWfGdvr6NI/hqdefault.jpg" alt="Museomix 2021 — staircase projection" width="360"></a><br><sub>Museomix 2021 · Archimix</sub></td>
<td align="center" width="50%"><a href="2023-thegame/"><img src="https://raw.githubusercontent.com/Tux-Inc/TheGame/main/.github/screenshots/runner.png" alt="TheGame — Runner mode" width="360"></a><br><sub>TheGame · Runner mode</sub></td>
</tr>
<tr>
<td align="center"><a href="2024-springjam/"><img src=".assets/springjam-lobby.png" alt="SpringJam — lobby" width="360"></a><br><sub>SpringJam · lobby</sub></td>
<td align="center"><a href="2024-gif/"><img src="https://raw.githubusercontent.com/AlexandreDFM/GIF_2024/main/docs/screenshots/landing.jpg" alt="Eumag — landing page" width="360"></a><br><sub>GIF 2024 · Eumag 🥇</sub></td>
</tr>
<tr>
<td align="center"><a href="2025-ladriftance/"><img src=".assets/ladriftance-drive.gif" alt="La Driftance — drifting through the funfair" width="360"></a><br><sub>La Driftance · drifting through the funfair</sub></td>
<td align="center"><a href="2026-codecontest/"><img src="2026-codecontest/docs/img/example3.svg" alt="CodeContest — circles covered by polygons" width="260"></a><br><sub>CodeContest · circles covered by polygons</sub></td>
</tr>
</table>

## Projects

| Year | Event | Project | Stack | Team | Folder |
|---|---|---|---|---|---|
| 2021 | Museomix 2021 — Espace de l'Art Concret, Mouans-Sartoux | **Archimix**: video projections mixing the museum's present with its past as a castle | Python, Raspberry Pi | [@AlexandreDFM](https://github.com/AlexandreDFM), [@QuentinBriand](https://github.com/QuentinBriand) (Techdivers) | [`2021-museomix/`](2021-museomix/) |
| 2023 | Epitech Game Jam, Nice | **TheGame**: 2D arena and runner game | C++, SFML | [@lionelrs](https://github.com/lionelrs), [@AlexandreDFM](https://github.com/AlexandreDFM), [@cram0](https://github.com/cram0), [@Livoooo](https://github.com/Livoooo), [@frenchkiwi](https://github.com/frenchkiwi) | [`2023-thegame/`](2023-thegame/) (submodule) |
| 2024 | Spring Jam | **SpringJam**: a game about moms | Godot, GDScript | [@AlexandreDFM](https://github.com/AlexandreDFM), [@maximepitech](https://github.com/maximepitech), [@frenchkiwi](https://github.com/frenchkiwi) | [`2024-springjam/`](2024-springjam/) (submodule, private) |
| 2024 | GIF 2024 Global Innovator Hackathon — Daegu (🥇 first place) | **Eumag**: a cappella voice platform | TypeScript | [@LLEJAILLE](https://github.com/LLEJAILLE), [@AntoineZK](https://github.com/AntoineZK), [@AlexandreDFM](https://github.com/AlexandreDFM) | [`2024-gif/`](2024-gif/) (submodule) |
| 2025 | Hackathon | **La Driftance**: arcade horror drift game in a haunted funfair | Unity, C# | [@AlexandreDFM](https://github.com/AlexandreDFM), [@frenchkiwi](https://github.com/frenchkiwi), [@galypack](https://github.com/galypack) | [`2025-ladriftance/`](2025-ladriftance/) (submodule, private) |
| 2026 | Coding contest | **CodeContest**: covering circles with polygons of minimal area | C, C++, Haskell | [@AlexandreDFM](https://github.com/AlexandreDFM) — thanks to [@xJundo](https://github.com/xJundo) for a shared version | [`2026-codecontest/`](2026-codecontest/) |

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
