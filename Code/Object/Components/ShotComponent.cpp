#include "ShotComponent.h"

#include "../../Window/Input.h"
#include "../GameObjectManager.h"
#include "../GameObjects/Bullet.h"
#include "../GameObjects/GameObject.h"

void ShotComponent::initialize(GameObject& owner) {
	_connection = EventDispatcher::instance().subscribe(EventDispatcher::EEventType::MouseLeftDown, [&owner]() {
		GameObjectManager::instance().addObj<Bullet>(PolygonBase::ShapeType::Quad, owner.getPosition(), {1.f, 1.f, 1.f, 1.f}, {});
	});
}