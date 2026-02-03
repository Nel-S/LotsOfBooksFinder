# Lots-of-Books Finder

[Stronghold library](https://minecraft.wiki/w/Stronghold?oldid=3343066#Rooms) chests in *Minecraft: Java Edition*, versions 1.7.2&ndash;1.8.9, had a few interesting quirks.
- They could add up to twenty [enchanted books](https://minecraft.wiki/w/Enchanted_Book?oldid=3341267),
- whose enchantments would all be identical,
- and which would be equivalent to a roll from a fully-maxed-out [enchanting table](https://minecraft.wiki/w/Enchanting_Table?oldid=3323450).

This is code <!-- capable of finding --> attempting to find such a chest.

## Requirements
- A [Java installation](https://www.oracle.com/java/technologies/downloads).
- [Git](https://git-scm.com/install).

## Installation and Usage
Download this repository by opening a terimnal of your choosing, and running `git clone https://github.com/Nel-S/LotsOfBooksFinder.git`. After you enter the newly-downloaded folder, the same terminal command is then used to apply each filter.
```sh
./gradlew run --args "<filter name> <input filepath, for all except the first filter> <output filepath>"
```
If your filepaths contain spaces, wrap the filepath in single quotes. For example, `... --args "ChestSlots ./myInputList.txt './My Output List.txt'"`.

Valid filter names include:
- `TwentyBooks` or `1`: Recovers all internal java.util.Random states theoretically able to place twenty enchanted books in a chest. This can take a few hours.
  - Output is in the form `[chest loot internal state]`.
- `ChestSlots` or `2`: Filters the internal states to those that actually would place more than `MINIMUM_BOOKS_THRESHOLD` books in the same chest. Depending on the threshold, this can take anywhere from seconds to days.
  - Input is in the form `[chest loot internal state]`; output is in the form `[chest loot internal state]`.
- `StrongholdGenerationPoint` or `3`: Converts the internal states to structure seeds (lowest 3/4ths of worldseeds) + chest chunk coordinates collectively able to generate a stronghold that theoretically could place a chest in that chunk with one of the internal states. This will generate millions of results and would take days to do so; it is best to generate and use only a subset of the possible results.
  - Input is in the form `[internal state]`; output is in the form `[structure seed], [chest chunk X], [chest chunk Z], [chest loot internal state]`.
<!-- - `StrongholdDisplacements` or `4`: Filters the ...
  - Input is in the form `[structure seed], [chest chunk X], [chest chunk Z], [chest loot internal state]`; output is in the form `[structure seed], [stronghold generation point chunk X], [stronghold generation point chunk Z], [chest chunk X], [chest chunk Z], [chest loot internal state], [# of required java.util.Random advancements]`.
- `a` or `5`: Filters the ...
  - Input is in the form `[structure seed], [chest chunk X], [chest chunk Z], [chest loot internal state], [# of required java.util.Random advancements]`; output is in the form `[structure seed], [stronghold generation point chunk X], [stronghold generation point chunk Z], [chest chunk X], [chest chunk Z], [chest loot internal state], [# of required java.util.Random advancements]`. -->


## Acknowledgements
Thank you to
- the developers of Visual Studio Code's [Extension Pack for Java](https://open-vsx.org/vscode/item?itemName=vscjava.vscode-java-pack) (and its underlying extensions) for automating much of the file setup, Gradle initialization, and workflow.
- Rayferric for providing [example `build.gradle` code](https://github.com/rayferric/regen/blob/ebc0be147b50e4ec0fca429f874bfd12f5cde2fe/README.md#gradle) for adding a dependency to one's project.
- Matthew Bolan et al. for developing [LattiCG](https://github.com/mjtb49/LattiCG), and Neil for uploading [example LattiCG code](https://github.com/mjtb49/LattiCG/blob/11e007edf4485dc236f26e71bc4420ec157c5430/src/test/java/com/seedfinding/latticg/reversal/DungeonTest.java) for reversing a monster room's floor pattern, which served as an excellent example.
- The maintainers of [Ornithe's feather mappings](https://github.com/OrnitheMC/feather), [Desmos](https://www.desmos.com/calculator), and [Cubiomes](https://github.com/cubitect/cubiomes) <small>and yes, [Stack Overflow](https://stackoverflow.com)</small>, for all providing invaluable tools or reference code.

THIS IS NOT AN OFFICIAL MINECRAFT PRODUCT, AND HAS NOT BEEN APPROVED BY OR BEEN ASSOCIATED WITH MOJANG A.B. OR MICROSOFT CORPORATION.