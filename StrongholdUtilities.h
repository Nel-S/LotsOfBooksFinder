#ifndef LOTSOFBOOKSFINDER_STRONGHOLDUTILITIES_H_
#define LOTSOFBOOKSFINDER_STRONGHOLDUTILITIES_H_

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "cubiomes/biomes.h"
#include "cubiomes/finders.h"
#include "cubiomes/rng.h"

static const int32_t MIN_STRONGHOLD_CHUNK_MAGNITUDE = 40;
static const int32_t MAX_STRONGHOLD_CHUNK_MAGNITUDE = 72; // Technically 71.999999999999992...
static const int32_t MAX_STRONGHOLD_GENERATION_POINT_BLOCK_DISPLACEMENT = 112;
/* This is slightly inaccurate because the 112-block radius depends on the Northwest x/z corner
   of the starting spiral staircase piece, which can be rotated.
   If it comes down to it, we can go back and make this more precise.*/
static const int32_t MAX_STRONGHOLD_BLOCK_RADIUS = 112;

// WARNING: This only works when the displacements are multiples of 16.
static const int32_t MAX_STRONGHOLD_CHUNK_DISPLACEMENT = MAX_STRONGHOLD_GENERATION_POINT_BLOCK_DISPLACEMENT/16 + MAX_STRONGHOLD_BLOCK_RADIUS/16;

#ifdef __cplusplus
extern "C" {
#endif

static inline int32_t int32Min(int32_t a, int32_t b) {
	return a < b ? a : b;
}
static inline int32_t int32Max(int32_t a, int32_t b) {
	return a > b ? a : b;
}
static inline double doubleMax(double a, double b) {
	return a > b ? a : b;
}

static inline void getFirstStrongholdFirstStageGenerationPointChunk(uint64_t structureSeed, Pos *const generationPointChunk) {
	*generationPointChunk = initFirstStronghold(NULL, MC_1_8_9, structureSeed);
}

static inline size_t getPossibleDisplacementChunks(Pos *const possibleDisplacementChunks, size_t possibleDisplacementChunksCapacity) {
	if (!possibleDisplacementChunks) return 0;

	const int32_t MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT = MAX_STRONGHOLD_GENERATION_POINT_BLOCK_DISPLACEMENT/16;
	// const int32_t MAX_POSSIBLE_DISPLACEMENT_CHUNKS = (2*MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT + 1)*(2*MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT + 1);

	size_t i = 0;
	for (int32_t chunkX = -MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; chunkX <= MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; ++chunkX) {
		for (int32_t chunkZ = -MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; chunkZ <= MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; ++chunkZ) {
			if (i >= possibleDisplacementChunksCapacity) return i;
			possibleDisplacementChunks[i].x = chunkX;
			possibleDisplacementChunks[i].z = chunkZ;
			++i;
		}
	}
	return i;
}

static inline double getChestChunkPenalty(const Pos *const chestCoordinate) {
	int32_t lowerBoundDisplacedX = int32Max(abs(chestCoordinate->x) - MAX_STRONGHOLD_CHUNK_DISPLACEMENT,0);
	int32_t lowerBoundDisplacedZ = int32Max(abs(chestCoordinate->z) - MAX_STRONGHOLD_CHUNK_DISPLACEMENT,0);
	double lowerBoundPenalty = doubleMax(
		MIN_STRONGHOLD_CHUNK_MAGNITUDE - sqrt(
			lowerBoundDisplacedX*lowerBoundDisplacedX + lowerBoundDisplacedZ*lowerBoundDisplacedZ
		),
		0.
	);

	int upperBoundDisplacedX = abs(chestCoordinate->x) + MAX_STRONGHOLD_CHUNK_DISPLACEMENT;
	int upperBoundDisplacedZ = abs(chestCoordinate->z) + MAX_STRONGHOLD_CHUNK_DISPLACEMENT;
	double upperBoundPenalty = doubleMax(
		sqrt(
			upperBoundDisplacedX*upperBoundDisplacedX + upperBoundDisplacedZ*upperBoundDisplacedZ
		) - MAX_STRONGHOLD_CHUNK_MAGNITUDE,
		0.
	);
	return lowerBoundPenalty*lowerBoundPenalty + upperBoundPenalty*upperBoundPenalty;
}

static inline int chestChunkComparison(const void *const first, const void *const second) {
	double firstPenalty = getChestChunkPenalty((const Pos *)first);
	double secondPenalty = getChestChunkPenalty((const Pos *)second);
	return firstPenalty < secondPenalty ? -1 :
			secondPenalty < firstPenalty ? 1 :
			0;
}

static inline size_t getViableChestChunks(Pos *const chestChunks, size_t chestChunkCapacity) {
		// final ArrayList<Pair<Integer, Integer>> chestChunks = new ArrayList<Pair<Integer, Integer>>(24000);
		if (!chestChunks) return 0;
		size_t i = 0;

		// Range of possible 1:16 x-coordinates
		int32_t minimumXChunk = -MAX_STRONGHOLD_CHUNK_MAGNITUDE - MAX_STRONGHOLD_CHUNK_DISPLACEMENT;
		int32_t maximumXChunk = MAX_STRONGHOLD_CHUNK_MAGNITUDE + MAX_STRONGHOLD_CHUNK_DISPLACEMENT;
		for (int32_t chunkX = minimumXChunk; chunkX <= maximumXChunk; ++chunkX) {
			int32_t offsetXChunkForMin = int32Min(
				abs(chunkX) + MAX_STRONGHOLD_CHUNK_DISPLACEMENT,
				MIN_STRONGHOLD_CHUNK_MAGNITUDE
			);
			int32_t offsetXChunkForMax = int32Min(
				int32Max(
					abs(chunkX) - MAX_STRONGHOLD_CHUNK_DISPLACEMENT,
					0
				), MAX_STRONGHOLD_CHUNK_MAGNITUDE
			);
			// Range of possible 1:16 z-coordinates for the current x-coordinate
			double minimumZChunkPreDisplacement = sqrt(
				MIN_STRONGHOLD_CHUNK_MAGNITUDE*MIN_STRONGHOLD_CHUNK_MAGNITUDE - offsetXChunkForMin*offsetXChunkForMin
			);
			double maximumZChunkPreDisplacement = sqrt(
				MAX_STRONGHOLD_CHUNK_MAGNITUDE*MAX_STRONGHOLD_CHUNK_MAGNITUDE - offsetXChunkForMax*offsetXChunkForMax
			);
			for (
				int32_t chunkZ = int32Max(
					(int32_t)round(minimumZChunkPreDisplacement) - MAX_STRONGHOLD_CHUNK_DISPLACEMENT,
					0
				);
				chunkZ <= (int32_t)round(maximumZChunkPreDisplacement) + MAX_STRONGHOLD_CHUNK_DISPLACEMENT;
				++chunkZ
			) {
				if (i >= chestChunkCapacity) return i;
				chestChunks[i].x = chunkX;
				chestChunks[i].z = chunkZ;
				++i;
			}
			for (
				int32_t chunkZ = int32Min(
					(int32_t)round(-minimumZChunkPreDisplacement) + MAX_STRONGHOLD_CHUNK_DISPLACEMENT,
					-1
				);
				chunkZ <= (int32_t)round(-maximumZChunkPreDisplacement) - MAX_STRONGHOLD_CHUNK_DISPLACEMENT;
				--chunkZ
			) {
				if (i >= chestChunkCapacity) return i;
				chestChunks[i].x = chunkX;
				chestChunks[i].z = chunkZ;
				++i;
			}
		}

		// Sort to maximize [...]
		qsort(chestChunks, i, sizeof(*chestChunks), chestChunkComparison);
		return i;
	}

	static inline bool strongholdGenerationPointIsCloseEnough(const Pos *const strongholdGenerationPointChunk, const Pos *const chestChunk) {
		return strongholdGenerationPointChunk && chestChunk && (
			abs(chestChunk->x - strongholdGenerationPointChunk->x) <= MAX_STRONGHOLD_CHUNK_DISPLACEMENT
		) && (
			abs(chestChunk->z - strongholdGenerationPointChunk->z) <= MAX_STRONGHOLD_CHUNK_DISPLACEMENT
		);
	}

#ifdef __cplusplus
}
#endif

#endif // LOTSOFBOOKSFINDER_STRONGHOLDUTILITIES_H_
