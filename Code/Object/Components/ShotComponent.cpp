#include "ShotComponent.h"

#include "../../Window/Input.h"
#include "../GameObjectManager.h"
#include "../GameObjects/GameObject.h"
#include "../GameObjects/Bullet.h"
#include "../../EventDispatcher.h"

void ShotComponent::initialize(GameObject& owner) {
	EventDispatcher::instance().subscribe(EEventType::MouseLeftDown, []() {
		GameObjectManager::instance().addObj<Bullet>(PolygonShapeType::Quad, { 0.f, 0.f, 0.f }, { 1.f, 1.f, 1.f, 1.f }, {});
	});
}