#include "GameObject.h"

GameObject::GameObject(bool active)
	: m_active(active) {
}

void GameObject::setActive(bool active) {
	m_active = active;
}

bool GameObject::isActive() const {
	return m_active;
}