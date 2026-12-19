#ifndef GRID_H
#define GRID_H

#include <vector>
#include "particle.h"

struct Grid {
    double cellSize;
    int cols, rows;
    std::vector<std::vector<int>> cells; // each cell stores particle indices

    Grid(double boxW, double boxH, double maxRadius) {
        cellSize = maxRadius * 2.0;
        cols = (int)(boxW / cellSize) + 1;
        rows = (int)(boxH / cellSize) + 1;
        cells.resize(cols * rows);
    }

    void clear() {
        for (auto &cell : cells) cell.clear();
    }

    void insert(int idx, double x, double y) {
        int cx = (int)(x / cellSize);
        int cy = (int)(y / cellSize);
        // clamp to grid bounds
        if (cx < 0) cx = 0;
        if (cx >= cols) cx = cols - 1;
        if (cy < 0) cy = 0;
        if (cy >= rows) cy = rows - 1;
        cells[cy * cols + cx].push_back(idx);
    }

    // get all particle indices in the 9 neighboring cells
    std::vector<int> neighbors(double x, double y) {
        std::vector<int> result;
        int cx = (int)(x / cellSize);
        int cy = (int)(y / cellSize);

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int nx = cx + dx;
                int ny = cy + dy;
                if (nx >= 0 && nx < cols && ny >= 0 && ny < rows) {
                    auto &cell = cells[ny * cols + nx];
                    for (int idx : cell) {
                        result.push_back(idx);
                    }
                }
            }
        }
        return result;
    }
};

#endif