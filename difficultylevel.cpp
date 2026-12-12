#include "difficultylevel.h"

DifficultyLevel::DifficultyLevel(const QString &p_name, uint8_t p_numberOfRows, uint8_t p_numberOfColumns)
    : name{p_name}
    , numberOfRows{p_numberOfRows}
    , numberOfColumns{p_numberOfColumns}
{
}

QString DifficultyLevel::getName() const
{
    return name;
}

uint8_t DifficultyLevel::getNumberOfRows() const
{
    return numberOfRows;
}

uint8_t DifficultyLevel::getNumberOfColumns() const
{
    return numberOfColumns;
}

uint32_t DifficultyLevel::getRequiredNumberOfImages() const
{
    return static_cast<uint32_t>(numberOfRows) * numberOfColumns / 2u;
}

int getHighestAvailableDifficultyLevel(const std::vector<DifficultyLevel> &p_levels, uint32_t p_availableImages)
{
    int highestAvailableLevel{-1};
    for(std::size_t level{0}; level < p_levels.size(); level++) {
        if(p_availableImages >= p_levels.at(level).getRequiredNumberOfImages()) {
            highestAvailableLevel = static_cast<int>(level);
        }
    }
    return highestAvailableLevel;
}

bool isDifficultyLevelAvailable(const std::vector<DifficultyLevel> &p_levels, DifficultyLevels p_level, uint32_t p_availableImages)
{
    return p_availableImages >= p_levels.at(p_level).getRequiredNumberOfImages();
}
