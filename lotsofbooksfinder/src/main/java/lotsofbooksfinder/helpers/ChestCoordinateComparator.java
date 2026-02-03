package lotsofbooksfinder.helpers;

import java.util.Comparator;

import com.seedfinding.latticg.util.Pair;

public class ChestCoordinateComparator implements Comparator<Pair<Integer, Integer>> {

	public double getChestCoordinatePenalty(Pair<Integer, Integer> chestCoordinate) {
		int lowerBoundDisplacedX = Math.max(Math.abs(chestCoordinate.getFirst()) - 14,0);
		int lowerBoundDisplacedZ = Math.max(Math.abs(chestCoordinate.getSecond()) - 14,0);
		double lowerBoundPenalty = Math.max(
			StrongholdUtilities.MIN_STRONGHOLD_CHUNK_MAGNITUDE - Math.sqrt(
				lowerBoundDisplacedX*lowerBoundDisplacedX + lowerBoundDisplacedZ*lowerBoundDisplacedZ
			),
			0.
		);

		int upperBoundDisplacedX = Math.abs(chestCoordinate.getFirst()) + 14;
		int upperBoundDisplacedZ = Math.abs(chestCoordinate.getSecond()) + 14;
		double upperBoundPenalty = Math.max(
			Math.sqrt(
				upperBoundDisplacedX*upperBoundDisplacedX + upperBoundDisplacedZ*upperBoundDisplacedZ
			) - StrongholdUtilities.MAX_STRONGHOLD_CHUNK_MAGNITUDE,
			0.
		);
		return lowerBoundPenalty*lowerBoundPenalty + upperBoundPenalty*upperBoundPenalty;
	}

	public int compare(Pair<Integer, Integer> first, Pair<Integer, Integer> second) {
		double firstPenalty = this.getChestCoordinatePenalty(first);
		double secondPenalty = this.getChestCoordinatePenalty(second);
		return firstPenalty < secondPenalty ? -1 :
		       secondPenalty < firstPenalty ? 1 :
			   0;
	}
}
