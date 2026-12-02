#include "../layers/ImportPopup.h"

#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/EditButtonBar.hpp>
#include <Geode/binding/GameManager.hpp>

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {

	void onImgToGD(CCObject*) {
		auto* rawSelected = this->getSelectedObjects();
		if (!rawSelected) {
			FLAlertLayer::create(
				"Info",
				"You have to choose <cg>exactly one</c> object to be the down-left corner of the image!",
				"OK"
			)->show();
			return;
		}

		auto selectedObjs = CCArrayExt<GameObject*>(rawSelected);
		if (selectedObjs.size() != 1 || !selectedObjs[0]) {
			FLAlertLayer::create(
				"Info",
				"You have to choose <cg>exactly one</c> object to be the down-left corner of the image!",
				"OK"
			)->show();
			return;
		}

		if (auto* importPopup = ImportPopup::create(selectedObjs[0]->getPosition())) {
			importPopup->show();
		}
	}

	void createMoveMenu() {
		EditorUI::createMoveMenu();

		auto* btn = this->getSpriteButton(
			"geometrize2gd.png"_spr,
			menu_selector(MyEditorUI::onImgToGD),
			nullptr,
			0.9f
		);

		if (btn && m_editButtonBar && m_editButtonBar->m_buttonArray) {
			m_editButtonBar->m_buttonArray->addObject(btn);

			auto* gm = GameManager::sharedState();
			auto rows = gm ? gm->getIntGameVariable("0049") : 3;
			auto columns = gm ? gm->getIntGameVariable("0050") : 9;
			m_editButtonBar->reloadItems(rows, columns);
		}
	}
};
