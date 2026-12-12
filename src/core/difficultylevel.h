#pragma once

#include <QString>

#include <cstdint>
#include <vector>

enum DifficultyLevels { EASY = 0, MEDIUM = 1, HARD = 2 };

class DifficultyLevel
{
public:
    DifficultyLevel(const QString &p_name, uint8_t p_numberOfRows, uint8_t p_numberOfColumns);

    QString getName() const;
    uint8_t getNumberOfRows() const;
    uint8_t getNumberOfColumns() const;
    uint32_t getRequiredNumberOfImages() const;

private:
    QString name;
    uint8_t numberOfRows;
    uint8_t numberOfColumns;
};

int getHighestAvailableDifficultyLevel(const std::vector<DifficultyLevel> &p_levels, uint32_t p_availableImages);
bool isDifficultyLevelAvailable(const std::vector<DifficultyLevel> &p_levels, DifficultyLevels p_level, uint32_t p_availableImages);
