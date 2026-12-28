#pragma once
#include "game_state.h"
#include "editor_actions.h"
#include "middle_system_registrar.h"
#include "middle_shape_utils.h"
#include "MidComp/LoopSociety.h"
#include "MidComp/EditorConfigs.h"
#include "abstract_ui.h"

class EditorUiSystem : public middle::MiddleGameplaySystem {
public:
	EditorUiSystem() {
		systemUpdateType = middle::SystemUpdateType::POSTFRAME;
		systemModeType = middle::SystemModeType::ENGINE;
	}

	void init(middle::GameState* gameState) {

	}

	void editorUi(middle::GameState* gameState) {
		middle::Id& editorConfigs =
			middle::findFirstShapeWithComp(gameState, middle::getTypeId<components::EditorConfigs>());

		components::EditorConfigs* configs = nullptr;
		if (editorConfigs.index != middle::UNASSIGNED) {
			auto& configShape = middle::getShape(gameState, editorConfigs.index);
			configs = middle::getComponent<components::EditorConfigs>(configShape);
		}

		using namespace middleUI;
		START_MIDGUI(gameState);

		midguiBegin("Control");
		if (midguiButton("undo")) {
			if (gameState->editorState.actionHistory.size() > 0) {
				int lastIndex = gameState->editorState.actionHistory.size() - 1;
				int targetIndex = lastIndex - gameState->editorState.historySinkDepth;
				auto actionToUndo = gameState->editorState.actionHistory[targetIndex];
				gameState->undoQueue.push(actionToUndo);
				++gameState->editorState.historySinkDepth;
			}
		}
		if (midguiButton("redo")) {
			if (gameState->editorState.historySinkDepth > 0) {
				int lastIndex = gameState->editorState.actionHistory.size() - 1;
				--gameState->editorState.historySinkDepth;
				int targetIndex = lastIndex - gameState->editorState.historySinkDepth;
				auto actionToRedo = gameState->editorState.actionHistory[targetIndex];
				gameState->actionQueue.push(actionToRedo);
			}
		}
		if (midguiButton("reset")) {
			gameState->reset = true;
		}
		if (midguiButton("play")) {
			gameState->middleState.applicationMode = middle::ApplicationMode::GAME_MODE;
		}
		midguiEnd();

		midguiBegin("Editor");
		static const char* items[] = { "SELECT MODE", "SPHERE MODE", "CONSTRAINT MODE", "CAMERA MODE", "LOOP_MODE" };
		int currentItem = static_cast<int>(gameState->editorState.creationMode);
		int itemsSize = MID_ARRAYSIZE(items);
		midguiCombo("Select things to add", items, currentItem, itemsSize);
		gameState->editorState.creationMode = static_cast<middle::CreationMode>(currentItem);
		midguiEnd();

		midguiBegin("Scene Manager");
		midguiSeparator();
		if (!gameState->sceneNames.empty()) {
			std::string activeScene = "ActiveScene: " + gameState->activeSceneName;
			midguiText(activeScene.c_str());
		}

		enum class SceneAction {
			Load,
			Import
		};
		static SceneAction sceneAction = SceneAction::Load;

		if (midguiButton("OPEN SCENE")) {
			sceneAction = SceneAction::Load;
			midguiOpenPopup("Scene Selector");
		}
		if (midguiButton("IMPORT SCENE")) {
			sceneAction = SceneAction::Import;
			midguiOpenPopup("Scene Selector");
		}

		if (midguiBeginPopup("Scene Selector")) {
			for (const auto& name : gameState->sceneNames) {
				if (midguiButton(name.c_str())) {
					if (sceneAction == SceneAction::Load) {
						middle::queueAction(gameState, std::make_shared<middle::EditorActionLoadScene>(name));
					}
					else {
						middle::queueEditorAction(gameState, std::make_shared<middle::EditorActionImportScene>("../assets/scenes/", name));
					}
					midguiCloseCurrentPopup();
				}
			}
			midguiEndPopup();
		}

		if (midguiButton("IMPORT SHAPE")) {
			midguiOpenPopup("Shape Selector");
		}
		if (midguiBeginPopup("Shape Selector")) {
			for (const auto& name : gameState->shapeNames) {
				if (midguiButton(name.c_str())) {
					middle::queueEditorAction(gameState, std::make_shared<middle::EditorActionImportScene>("../assets/shapes/", name));
					midguiCloseCurrentPopup();
				}
			}
			midguiEndPopup();
		}

		if (midguiButton("ADD NEW SCENE")) {
			midguiOpenPopup("New Scene Popup");
		}
		static char newSceneName[128] = "";
		if (midguiBeginPopup("New Scene Popup")) {
			middle::insertInputBlock(gameState, middle::InputBlockers::KEYBOARD_BLOCK);
			midguiText("Enter new scene name:");
			midguiInputText("##newSceneName", newSceneName, MID_ARRAYSIZE(newSceneName));

			if (midguiButton("Add")) {
				if (newSceneName[0] != '\0') {
					middle::queueAction(gameState, std::make_shared<middle::EditorActionNewScene>(newSceneName));
					newSceneName[0] = '\0';
					midguiCloseCurrentPopup();
				}
			}
			midguiSameLine();
			if (midguiButton("Cancel")) {
				newSceneName[0] = '\0';
				midguiCloseCurrentPopup();
			}
			midguiEndPopup();
		}

		if (midguiButton("Sync Generations")) {
			middle::loopInstances(gameState, [gameState](int j, middle::MiddleMan& shape) {
				auto loop = middle::getComponent<components::LoopSociety>(shape);
				if (loop) {
					for (int index = 0; index < loop->loopMemberIds.size(); ++index) {
						loop->loopMemberIds[index] = gameState->ids[loop->loopMemberIds[index].index];
					}
					if (loop->parentLoopId.index != middle::UNASSIGNED) {
						loop->parentLoopId = gameState->ids[loop->parentLoopId.index];
					}
				}
				return true;
			});
		}
		midguiEnd();

		midguiBegin("System Manager");
		if (midguiButton("IMPORT SYSTEM")) {
			midguiOpenPopup("System Selector");
		}
		if (midguiButton("IMPORT COMPONENT")) {
			midguiOpenPopup("Component Selector");
		}

		if (midguiBeginPopup("System Selector")) {
			for (const auto& name : gameState->systemNames) {
				if (midguiButton(name.c_str())) {
					middle::queueEditorAction(gameState, std::make_shared<middle::EditorActionImportSystem>(name));
					midguiCloseCurrentPopup();
				}
			}
			midguiEndPopup();
		}

		if (midguiBeginPopup("Component Selector")) {
			middle::insertInputBlock(gameState, middle::InputBlockers::MOUSE_BLOCK);
			for (const auto& name : gameState->componentNames) {
				if (midguiButton(name.c_str())) {
					middle::queueEditorAction(
						gameState,
						std::make_shared<middle::EditorActionImportComponent>(name, middle::getSelectedShapes(gameState))
					);
					midguiCloseCurrentPopup();
				}
			}
			midguiEndPopup();
		}

		if (midguiButton("ADD NEW SCRIPT")) {
			midguiOpenPopup("New Script Popup");
		}
		static char newScriptName[128] = "";
		if (midguiBeginPopup("New Script Popup")) {
			middle::insertInputBlock(gameState, middle::InputBlockers::KEYBOARD_BLOCK);
			midguiText("Enter new initSystem name:");
			midguiInputText("##newScriptName", newScriptName, MID_ARRAYSIZE(newScriptName));

			static const char* systemItems[] = { "SYSTEM", "COMPONENT" };
			static int selectedSystemItem = 0;
			midguiCombo("Component or System?", systemItems, selectedSystemItem, MID_ARRAYSIZE(systemItems));

			if (midguiButton("Add")) {
				if (newScriptName[0] != '\0') {
					if (selectedSystemItem == 0) {
						middle::queueAction(gameState, std::make_shared<middle::EditorActionNewSystem>(newScriptName));
					}
					else {
						middle::queueAction(gameState, std::make_shared<middle::EditorActionNewComponent>(newScriptName));
					}
					newScriptName[0] = '\0';
					midguiCloseCurrentPopup();
				}
			}
			midguiSameLine();
			if (midguiButton("Cancel")) {
				newScriptName[0] = '\0';
				midguiCloseCurrentPopup();
			}
			midguiEndPopup();
		}
		midguiEnd();
	}

	void gameEditorUi(middle::GameState* gameState) {
		using namespace middleUI;
		START_MIDGUI(gameState);

		midguiBegin("Control");
		if (midguiButton("Edit")) {
			gameState->middleState.applicationMode = middle::ApplicationMode::EDITOR_MODE;
		}
		midguiEnd();
	}

	void update(middle::GameState* gameState) override {
		if (gameState->middleState.applicationMode == middle::ApplicationMode::EDITOR_MODE) {
			editorUi(gameState);
		}
		if (gameState->middleState.applicationMode == middle::ApplicationMode::GAME_MODE) {
			gameEditorUi(gameState);
		}
	}
};

static middle::SystemRegistrar<EditorUiSystem> reg("EditorUiSystem");
