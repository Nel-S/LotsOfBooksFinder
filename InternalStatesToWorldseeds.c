// 

#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>

#include "ChunkRandomReversalC/chunkRandomReversal.h"
#include "core/bruteforce.h"
#include "cubiomes/biomes.h"
#include "cubiomes/features/stronghold.h"
#include "cubiomes/finders.h"
#include "cubiomes/generator.h"
#include "cubiomes/rng.h"
#include "StrongholdUtilities.h"

const uint64_t GLOBAL_START_INTEGER = 0;
const uint64_t GLOBAL_NUMBER_OF_INTEGERS = 0;
const int GLOBAL_NUMBER_OF_WORKERS = 8;
const char *INPUT_FILEPATH = "seedlists\\ChestSlotsInternalStates.txt";
const char *OUTPUT_FILEPATH = "seedlists\\s2.txt";
const bool TIME_PROGRAM = true;

DEFAULT_LOCALS_INITIALIZATION

const uint64_t MIN_CALLS_TO_TEST = 2*5*4 + 6; // Minimum advancements before a chest's loot is rolled
const uint64_t MAX_CALLS_TO_TEST = MIN_CALLS_TO_TEST + 3000;
const uint64_t INVERSE_LCG_MULTIPLER = 246154705703781;
const uint64_t INVERSE_LCG_ADDEND = 107048004364969;

int initializeGlobals(void) {
	return 0;
}

void runWorker(const void *const workerIndex) {
	Pos chestChunks[24000];
	if (!getViableChestChunks(chestChunks, sizeof(chestChunks)/sizeof(*chestChunks))) return;

	uint64_t structureSeeds[40];

	StrongholdIter sh;
	Generator g;
	setupGenerator(&g, MC_1_8_9, 0);

	// For each valid internal state of the chest:
	uint64_t lootInternalState;
	if (!getNextInteger(workerIndex, &lootInternalState)) return;
	do {
		// printf("[Loot internal state: %" PRIu64 "]\n", lootInternalState);
		// For each possible chest chunk coordinate:
		for (size_t i = 0; i < sizeof(chestChunks)/sizeof(*chestChunks); ++i) {
			Pos chestChunk = chestChunks[i];
			// printf("\t[Chest chunk: %d, %d]\n", chestChunk.x, chestChunk.z);
			Pos chestChunkMinBlock = {
				16*chestChunk.x + 8,
				16*chestChunk.z + 8,
			};
			Pos chestChunkMaxBlock = {
				16*chestChunk.x + 8 + 15,
				16*chestChunk.z + 8 + 15,
			};
			
			uint64_t currentInternalState = lootInternalState;
			if (MIN_CALLS_TO_TEST) {
				skipNextN(&currentInternalState, (UINT64_C(1) << 48) - MIN_CALLS_TO_TEST);
			}
			// And for each possible number of steps back:
			for (
				uint64_t stepsBack = MIN_CALLS_TO_TEST;
				stepsBack <= MAX_CALLS_TO_TEST;
				++stepsBack, currentInternalState = currentInternalState*INVERSE_LCG_MULTIPLER + INVERSE_LCG_ADDEND
			) {
				// printf("\t\t[Steps back: %" PRIu64 "]\n", stepsBack);
				// Get the internal state said number of steps back
				// Get the possible structure seeds for the given N-steps-back internal state and chest coordinates. Then for each of those:
				size_t structureSeedCount = reversePopulationSeed112(currentInternalState, chestChunk.x, chestChunk.z, structureSeeds, sizeof(structureSeeds)/sizeof(*structureSeeds));
				for (size_t j = 0; j < structureSeedCount; ++j) {
					uint64_t structureSeed = structureSeeds[j];
					// Make sure very first stronghold generation point is close enough to potentially reach chest coordinate
					Pos firstStrongholdGenerationPointChunk = initFirstStronghold(NULL, MC_1_8_9, structureSeed);
					firstStrongholdGenerationPointChunk.x >>= 4;
					firstStrongholdGenerationPointChunk.z >>= 4;
					// printf("\t\t\t[Structure seed: %" PRIu64 ", %d %d vs. %d %d]\n", structureSeed, firstStrongholdGenerationPointChunk.x, firstStrongholdGenerationPointChunk.z, chestChunk.x, chestChunk.z);
					if (!strongholdGenerationPointIsCloseEnough(&firstStrongholdGenerationPointChunk, &chestChunk)) continue;

					// Then for each possible stronghold chunk displacement:
					for (int32_t xChunkDisplacement = -MAX_STRONGHOLD_CHUNK_DISPLACEMENT; xChunkDisplacement <= MAX_STRONGHOLD_CHUNK_DISPLACEMENT; ++xChunkDisplacement) {
						int32_t displacedStrongholdChunkX = firstStrongholdGenerationPointChunk.x + xChunkDisplacement;
						for (int32_t zChunkDisplacement = -MAX_STRONGHOLD_CHUNK_DISPLACEMENT; zChunkDisplacement <= MAX_STRONGHOLD_CHUNK_DISPLACEMENT; ++zChunkDisplacement) {
							int32_t displacedStrongholdChunkZ = firstStrongholdGenerationPointChunk.z + zChunkDisplacement;
							// printf("\t\t\t\t[Displaced stronghold start%d %d]\n", displacedStrongholdChunkX, displacedStrongholdChunkZ);

							// Emulate the stronghold beginning at that coordinate
							// TODO: This is currently inaccurate for 1.8.9.
							Piece strongholdPieces[400];
							ssize_t pieceCount = getStrongholdPieces(strongholdPieces, sizeof(strongholdPieces)/sizeof(*strongholdPieces), MC_1_8_9, structureSeed, displacedStrongholdChunkX, displacedStrongholdChunkZ);

							// Make sure a library piece intersects the current chunk
							bool matchingLibraryFound = false;
							for (ssize_t l = 0; l < pieceCount && !matchingLibraryFound; ++l) {
								Piece currentPiece = strongholdPieces[l];
								if (currentPiece.type != SH_LIBRARY) continue;
								for (int m = 0; m < currentPiece.chestCount; ++m) {
									Pos currentChestPos = currentPiece.chestPoses[m];
									if (
										currentChestPos.x <= chestChunkMinBlock.x ||
										currentChestPos.x >= chestChunkMaxBlock.x ||
										currentChestPos.z <= chestChunkMinBlock.z ||
										currentChestPos.z >= chestChunkMaxBlock.z
									) continue;
									matchingLibraryFound = true;
									break;
								}
							}
							if (!matchingLibraryFound) continue;
							// TODO: Check that correct number of advancements occur

							// Check that biomes place stronghold at correct coordinate
							for (uint64_t upperBits = 0; upperBits < UINT64_C(1) << 16; ++upperBits) {
								uint64_t worldseed = (upperBits << 48) | structureSeed;
								printf("\t\t\t\t\t[Worldseed: %" PRId64 "]\n", worldseed);
								applySeed(&g, DIM_OVERWORLD, worldseed);
								initFirstStronghold(&sh, MC_1_8_9, structureSeed);
								nextStronghold(&sh, &g);
								if (
									sh.pos.x >> 4 != displacedStrongholdChunkX ||
									sh.pos.z >> 4 != displacedStrongholdChunkZ
								) continue;

								// Print output
								outputString(
									"%" PRIu64 " %" PRIu64 " %" PRId32 " %" PRId32 " %" PRIu64 " %d %d",
									worldseed, stepsBack,
									16*displacedStrongholdChunkX, 16*displacedStrongholdChunkZ, 
									lootInternalState,
									chestChunkMinBlock.x, chestChunkMinBlock.z
								);
							}
						}
					}
				}
			}
		}
	} while (getNextInteger(NULL, &lootInternalState));
}
