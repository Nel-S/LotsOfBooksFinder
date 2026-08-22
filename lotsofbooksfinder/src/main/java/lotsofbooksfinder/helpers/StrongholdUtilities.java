package lotsofbooksfinder.helpers;

import java.util.ArrayList;
import java.util.Random;

import com.seedfinding.latticg.util.Pair;

public class StrongholdUtilities {
	public static final int MIN_STRONGHOLD_CHUNK_MAGNITUDE = 40;
	public static final int MAX_STRONGHOLD_CHUNK_MAGNITUDE = 72; // Technically 71.999999999999992...
	public static final int MAX_STRONGHOLD_GENERATION_POINT_BLOCK_DISPLACEMENT = 112;
	// This is slightly inaccurate because the 112-block radius depends on the Northwest x/z corner
	// of the starting spiral staircase piece, which can be rotated.
	// If it comes down to it, we can go back and make this more precise.
	public static final int MAX_STRONGHOLD_BLOCK_RADIUS = 112;

	// WARNING: This only works when the displacements are multiples of 16.
	public static final int MAX_STRONGHOLD_CHUNK_DISPLACEMENT = StrongholdUtilities.MAX_STRONGHOLD_GENERATION_POINT_BLOCK_DISPLACEMENT/16 + StrongholdUtilities.MAX_STRONGHOLD_BLOCK_RADIUS/16;

	public static Pair<Integer, Integer> getFirstStrongholdFirstStageGenerationPointChunk(long structureSeed) {
		final Random random = new Random(structureSeed);
		double angle = Math.TAU * random.nextDouble();
		double magnitude = 40. + 32.*random.nextDouble();
		int preDisplacementStrongholdX = (int)Math.round(Math.cos(angle) * magnitude);
		int preDisplacementStrongholdZ = (int)Math.round(Math.sin(angle) * magnitude);
		return new Pair<Integer,Integer>(preDisplacementStrongholdX, preDisplacementStrongholdZ);
	}

	public static ArrayList<Pair<Integer, Integer>> getPossibleDisplacementChunks() {
		final int MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT = StrongholdUtilities.MAX_STRONGHOLD_GENERATION_POINT_BLOCK_DISPLACEMENT/16;
		final ArrayList<Pair<Integer, Integer>> possibleDisplacementChunks = new ArrayList<Pair<Integer, Integer>>(
			(2*MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT + 1)*(2*MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT + 1)
		);
		for (int chunkX = -MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; chunkX <= MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; ++chunkX) {
			for (int chunkZ = -MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; chunkZ <= MAX_STRONGHOLD_GENERATION_POINT_CHUNK_DISPLACEMENT; ++chunkZ) {
				possibleDisplacementChunks.add(new Pair<Integer, Integer>(chunkX, chunkZ));
			}
		}
		return possibleDisplacementChunks;
	}
}
