add_executable(TestRanking test_ranking.cpp)
add_test(NAME TestRanking COMMAND TestRanking)
target_link_libraries(TestRanking PRIVATE Qt${QT_VERSION_MAJOR}::Test MemoronaCore)

add_executable(TestDifficultyLevel test_difficultylevel.cpp)
add_test(NAME TestDifficultyLevel COMMAND TestDifficultyLevel)
target_link_libraries(TestDifficultyLevel PRIVATE Qt${QT_VERSION_MAJOR}::Test MemoronaCore)
