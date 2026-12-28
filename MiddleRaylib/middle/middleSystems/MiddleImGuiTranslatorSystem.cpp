#include "middle_state.h"
#include "imgui.h"
#include <vector>


class MiddleImGuiTranslatorSystem {
public:

	static void translateCall(int i, const middle::MiddleOutputState* const middleState, middle::MiddleInputState& inputState) {
		auto copyCall = middleState->uiCalls[i];
		switch (copyCall.type) {
		case(middleUI::Begin):
			ImGui::Begin(copyCall.label);
			break;
		case(middleUI::End):
			ImGui::End();
			break;
		case(middleUI::Text):
			ImGui::TextUnformatted(copyCall.stringVal.c_str());
			break;
		case(middleUI::Button):
			copyCall.boolVal = ImGui::Button(copyCall.label);
			break;
		case(middleUI::Checkbox):
			ImGui::Checkbox(copyCall.label, &copyCall.boolVal);
			break;
		case(middleUI::Combo):
			ImGui::Combo(copyCall.label, &copyCall.intVal, copyCall.items, copyCall.size);
			break;
		
		case(middleUI::OpenPopup):
			ImGui::OpenPopup(copyCall.label);
			break;
		case(middleUI::CloseCurrentPopup):
			ImGui::CloseCurrentPopup();
			break;
		case(middleUI::CollapsingHeader):
			ImGui::CollapsingHeader(copyCall.label);
			break;
		case(middleUI::RadioButton):
			copyCall.boolVal = ImGui::RadioButton(copyCall.label, copyCall.active);
			break;
		case(middleUI::InputText):
			if (copyCall.size > 0) {
				std::vector<char> inputBuffer(copyCall.size, '\0');
				for (size_t i = 0; i < copyCall.stringVal.size() && i + 1 < inputBuffer.size(); ++i) {
					inputBuffer[i] = copyCall.stringVal[i];
				}
				copyCall.boolVal = ImGui::InputText(copyCall.label, inputBuffer.data(), inputBuffer.size());
				copyCall.stringVal.assign(inputBuffer.data());
			}
			else {
				copyCall.boolVal = false;
				copyCall.stringVal.clear();
			}
			break;
		case(middleUI::SameLine):
			ImGui::SameLine();
			break;
		case(middleUI::Separator):
			ImGui::Separator();
			break;
		case(middleUI::SliderInt):
			ImGui::SliderInt(copyCall.label, &copyCall.intVal, copyCall.min, copyCall.max);
			break;
		}

		inputState.resultUiCalls.push_back(copyCall);
	}


	static void Update(const middle::MiddleOutputState* const middleState, middle::MiddleInputState& inputState) {
		inputState.resultUiCalls.clear();
		std::vector<bool> popupOpenStack;
		for (int i = 0; i < middleState->uiCalls.size(); ++i) {
			const auto& call = middleState->uiCalls[i];
			if (call.type == middleUI::BeginPopup) {
				bool parentPopupOpen = true;
				for (bool popupOpen : popupOpenStack) {
					if (!popupOpen) {
						parentPopupOpen = false;
						break;
					}
				}
				auto resultCall = call;
				resultCall.boolVal = parentPopupOpen && ImGui::BeginPopup(call.label);
				popupOpenStack.push_back(resultCall.boolVal);
				inputState.resultUiCalls.push_back(resultCall);
				continue;
			}
			if (call.type == middleUI::EndPopup) {
				if (!popupOpenStack.empty()) {
					if (popupOpenStack.back()) {
						ImGui::EndPopup();
					}
					popupOpenStack.pop_back();
				}
				inputState.resultUiCalls.push_back(call);
				continue;
			}

			bool popupContentVisible = true;
			for (bool popupOpen : popupOpenStack) {
				if (!popupOpen) {
					popupContentVisible = false;
					break;
				}
			}
			if (popupContentVisible) {
				translateCall(i, middleState, inputState);
			}
			else {
				inputState.resultUiCalls.push_back(call);
			}
		}
	}
};
