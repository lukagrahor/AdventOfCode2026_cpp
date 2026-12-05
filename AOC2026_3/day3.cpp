#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <tuple>
#include <chrono>
#include <cmath>

void findSquares(std::vector<std::tuple<int, int>> treeCoordinates, std::map<int, int> rowStartingIndexes);
void findAllSquares(std::vector<std::tuple<int, int>> treeCoordinates, std::map<int, int> rowStartingIndexes);
bool findVertice(std::vector<std::tuple<int, int>> treeCoordinates, int indexOfDesiredRow, int desiredRow, int desiredCol);

int main() {
	std::vector<std::tuple<int, int>> treeCoordinates;
	// searching for the right row takes quite some time - we keep a map of the index of the first tree in a row, so we can skip the lookup
	std::map<int, int> rowStartingIndexes;
	char input;

	std::cout << "Enter a map that consists of rows of trees - # and ground - . or q to stop" << std::endl;

	int row = 0;
	int col = 0;

	bool isFirstInRow = true;
	int treeIndex = 0;
	while (std::cin.get(input) && input != 'q') {
		if (input == '\n') {
			row++;
			col = 0;
			isFirstInRow = true;
			continue;
		}

		if (input == '#') {
			// store only tree coordinates
			std::tuple<int, int> coordinate(row, col);
			treeCoordinates.push_back(coordinate);
			if (isFirstInRow) {
				rowStartingIndexes[row] = treeIndex;
				isFirstInRow = false;
			}
			treeIndex++;
		}
		col++;
	}

	for (auto &i : treeCoordinates) { // if auto i without & is used, a copy is made for each element - with & a reference is made instead
		std::tie(row, col) = i;
		//std::cout << "Row: " << row << " Col: " << col << std::endl;
	}

	/*
	for (auto& i : rowStartingIndexes) {
		std::cout << "Row: " << i.first << " starting index: " << i.second << std::endl;
	}
	*/

	auto tStart = std::chrono::steady_clock::now();
	findSquares(treeCoordinates, rowStartingIndexes);
	auto tEnd = std::chrono::steady_clock::now();
	double ms = std::chrono::duration<double, std::milli>(tEnd - tStart).count();
	printf("Time taken for findSquares: %.3fms\n", ms);

	tStart = std::chrono::steady_clock::now();
	findAllSquares(treeCoordinates, rowStartingIndexes);
	tEnd = std::chrono::steady_clock::now();
	ms = std::chrono::duration<double, std::milli>(tEnd - tStart).count();
	printf("Time taken for findAllSquares: %.3fms\n", ms);

	return 0;
}

// Take one tree coordinate and search for a partner that is in the same row.
// If found, search for the last 2 coordinates that are in the same row, they also share the collumns with the first two vertices
void findSquares(std::vector<std::tuple<int, int>> treeCoordinates, std::map<int, int> rowStartingIndexes) {
	int squareCount = 0;
	std::tuple<int, int> currentTree;
	std::tuple<int, int> partnerTree;

	for (int i = 0; i < treeCoordinates.size(); i++) {
		currentTree = treeCoordinates[i];
		int row, col;
		std::tie(row, col) = currentTree;

		int partnerIndex = -1;

		// run it only for the first time for each tree
		for (int j = i + 1; j < treeCoordinates.size(); j++) {
			int nextRow = std::get<0>(treeCoordinates[j]);

			// rows are in order, so no later tree can match
			if (nextRow != row) {
				break; 
			}

			partnerTree = treeCoordinates[j];
			partnerIndex = j;

			// Use the distance between partners to find the row where the next two points will be
			// this works because we are searching for an unrotated square
			int partnerDistance = std::get<1>(partnerTree) - col;
			int desiredRow = row + partnerDistance;

			auto it = rowStartingIndexes.find(desiredRow);
			if (it == rowStartingIndexes.end()) continue; // there aro no trees in that row
			int indexOfDesiredRow = rowStartingIndexes[desiredRow];

			int count = 0;
			for (int j = indexOfDesiredRow; j < treeCoordinates.size(); j++) {
				int nextRow, nextCol;
				std::tie(nextRow, nextCol) = treeCoordinates[j];
				if (nextRow != desiredRow) {
					break;
				}
				if (nextCol == col || nextCol == std::get<1>(partnerTree)) {
					count++;
					if (count == 2) {
						squareCount++;
						break;
					}
				}
			}
		}
	}
	std::cout << "Square count: " << squareCount << std::endl;
}

// x and y distance between partners
// x distance tells us the size of edges
// to get the 3rd vertice add the x distance to the y of the first vertice
// the y distance is used to get the x of the 3rd vertice
// if the x of the first is smaller than the seconds, then the sqaure is tilted to the right
// in this case subtract the y distance from x
// if the square is tilted to the left do the same, but it will take the left two vertices instead of top two
void findAllSquares(std::vector<std::tuple<int, int>> treeCoordinates, std::map<int, int> rowStartingIndexes) {
	int squareCount = 0;
	std::tuple<int, int> currentTree;
	std::tuple<int, int> partnerTree;

	for (int i = 0; i < treeCoordinates.size(); i++) {
		currentTree = treeCoordinates[i];
		int row, col;
		std::tie(row, col) = currentTree;

		if (row == (treeCoordinates.size() - 1)) break; // in the last row there can't be a square's top edge

		int partnerIndex = -1;

		for (int j = i + 1; j < treeCoordinates.size(); j++) {
			int nextRow = std::get<0>(treeCoordinates[j]);

			partnerTree = treeCoordinates[j];
			partnerIndex = j;

			int partnerRow = std::get<0>(partnerTree);
			int partnerCol = std::get<1>(partnerTree);

			// only count when the partner is right of the original
			if (partnerCol <= col) continue;

			int partnerDistanceX = partnerCol - col;
			int partnerDistanceY = partnerRow - row;
			partnerDistanceX = abs(partnerDistanceX);

			int desiredRow1 = row + partnerDistanceX;
			int desiredRow2 = partnerRow + partnerDistanceX;

			auto it = rowStartingIndexes.find(desiredRow1);
			if (it == rowStartingIndexes.end()) continue;
			int indexOfDesiredRow1 = rowStartingIndexes[desiredRow1];

			it = rowStartingIndexes.find(desiredRow2);
			if (it == rowStartingIndexes.end()) continue;
			int indexOfDesiredRow2 = rowStartingIndexes[desiredRow2];

			int desiredCol1 = col - partnerDistanceY;
			int desiredCol2 = partnerCol - partnerDistanceY;
			if (desiredCol1 < 0 || desiredCol2 < 0) continue;

			if (!findVertice(treeCoordinates, indexOfDesiredRow1, desiredRow1, desiredCol1)) continue;
			if (!findVertice(treeCoordinates, indexOfDesiredRow2, desiredRow2, desiredCol2)) continue;

			squareCount++;
		}
	}
	std::cout << "Square count: " << squareCount << std::endl;
}

bool findVertice(std::vector<std::tuple<int, int>> treeCoordinates, int indexOfDesiredRow, int desiredRow, int desiredCol) {
	for (int j = indexOfDesiredRow; j < treeCoordinates.size(); j++) {
		int nextRow, nextCol;
		std::tie(nextRow, nextCol) = treeCoordinates[j];
		if (nextRow != desiredRow) {
			break;
		}
		if (nextCol == desiredCol) {
			return true;
		}
	}
	return false;
}