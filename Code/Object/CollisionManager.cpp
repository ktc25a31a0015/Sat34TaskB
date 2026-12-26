#include "CollisionManager.h"

#include "GameObjectManager.h"
#include "GameObjects/GameObject.h"
#include "Components/CollisionComponent.h"

#include <vector>
#include <cassert>

void CollisionManager::checkAll() {
	std::vector<GameObject*> objects = GameObjectManager::instance().findAllCompInObj<CollisionComponent>();

	for (auto& a : objects) {
		CollisionComponent* aCol = dynamic_cast<CollisionComponent*>(a->getComponent(typeid(CollisionComponent)));
		if (!aCol) {
			assert(false && "CollisionComponent がないオブジェを拾っています");

			return;
		}

		for (auto& b : objects) {
			if (a == b) continue;

			CollisionComponent* bCol = dynamic_cast<CollisionComponent*>(b->getComponent(typeid(CollisionComponent)));
			if (!bCol) {
				assert(false && "CollisionComponent がないオブジェを拾っています");

				return;
			}

			float range = aCol->getRadius() + bCol->getRadius();
			DirectX::XMFLOAT3 aPos = a->getPosition();
			DirectX::XMFLOAT3 diff = b->getPosition();
			diff.x -= aPos.x;
			diff.y -= aPos.y;
			diff.z -= aPos.z;

			if (std::abs(diff.x) > range) continue;
			if (std::abs(diff.z) > range) continue;
			if (std::abs(diff.y) > range) continue;

			aCol->onHit(*b);
			bCol->onHit(*a);
		}
	}
}