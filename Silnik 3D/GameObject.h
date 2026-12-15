#pragma once

class GameObject {
public:
	virtual ~GameObject() = default;

	void setActive(bool active);
	bool isActive() const;

protected:
	GameObject(bool active = true);

private:
	bool m_active;
};