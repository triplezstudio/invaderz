
add_library (invaderz_game_lib SHARED "")

set_target_properties(invaderz_game_lib PROPERTIES
	WINDOWS_EXPORT_ALL_SYMBOLS ON
	)

target_compile_definitions(invaderz_game_lib PRIVATE _CRT_SECURE_NO_WARNINGS)

set (CMAKE_POSITION_INDEPENDENT_CODE ON)

target_include_directories (invaderz_game_lib PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}
	)

target_sources (invaderz_game_lib PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/BossGameStage.cc
	${CMAKE_CURRENT_SOURCE_DIR}/BossLevel.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Constants.cc
	${CMAKE_CURRENT_SOURCE_DIR}/CoordinateConverter.cc
	${CMAKE_CURRENT_SOURCE_DIR}/EndStage.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Explosion.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Game.cc
	${CMAKE_CURRENT_SOURCE_DIR}/GameState.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Gun.cc
	${CMAKE_CURRENT_SOURCE_DIR}/IStage.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Level.cc
	${CMAKE_CURRENT_SOURCE_DIR}/PlayerUpdater.cc
	${CMAKE_CURRENT_SOURCE_DIR}/RegularGameStage.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Screen.cc
	${CMAKE_CURRENT_SOURCE_DIR}/StageFactory.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Subscreen.cc
	${CMAKE_CURRENT_SOURCE_DIR}/VectorUtils.cc
	${CMAKE_CURRENT_SOURCE_DIR}/Wave.cc
	${CMAKE_CURRENT_SOURCE_DIR}/WelcomeStage.cc
	)

target_link_libraries (invaderz_game_lib
	invaderz-interface-library
	runtime_lib
	app_lib
	assets_lib
	Eigen3::Eigen
	nlohmann_json::nlohmann_json
	)
