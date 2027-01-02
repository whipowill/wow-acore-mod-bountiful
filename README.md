# Bountiful for AzerothCore

An AzerothCore module that gives gathering a chance to pay a little gold on the spot.

Pick an herb, mine a vein or skin a beast, and now and then you get some coin with it: "Your gathering pays off: 1 gold 82 silver." The payout is worth a quest or two of your level, so it stays worth a stop.

## Install

Put the folder in `modules/`, re-run CMake and rebuild. There is no SQL to import and no client patch.

## Settings

Copy `conf/Bountiful.conf.dist` to `Bountiful.conf` and edit it.

| Option | Default | |
|---|---|---|
| `Bountiful.Enable` | `1` | `0` switches it off. |
| `Bountiful.Chance` | `15` | Percent chance that a gather pays. |
| `Bountiful.Herbalism`, `.Mining`, `.Skinning` | `1` | Which professions count. |
| `Bountiful.QuestsMin`, `.QuestsMax` | `1`, `2` | A payout is worth between this many average quests of your level. The server works that out from its own quests. |
| `Bountiful.CopperPerLevelMin`, `.CopperPerLevelMax` | `1000`, `1500` | Only used when the two options above are `0`: a payout is your level times a random number of copper between these two. |
| `Bountiful.CooldownSeconds` | `30` | Seconds after a payout before the same character can get another one. |

With the defaults, a payout is about this much (it follows the quests in your database):

| Level | Gold |
|---|---|
| 10 | 0.03 to 0.07 |
| 40 | 0.55 to 1.1 |
| 60 | 2 to 4 |
| 70 | 6 to 12 |
| 80 | 10 to 20 |

## Good to know

- An herb or ore vein counts once per player until it respawns, the same rule as for skill-ups.
- It still pays when your skill is at its maximum.
- The money goes to the one who gathers. It isn't shared with the group.
- It is new gold, not taken from anyone. Lower the chance or the number of quests if your economy is tight.

## License

[GNU Affero General Public License v3.0](LICENSE)

## External Links

- [AzerothCore](https://github.com/azerothcore/azerothcore-wotlk)
- [AzerothCore module guide](https://www.azerothcore.org/wiki/create-a-module)
