#ifndef _COLLISION_BOX_H_
#define _COLLISION_BOX_H_

#include "vector2.h"
#include "collision_layer.h"

#include<functional>

class CollisionManager;

class CollisionBox
{
	friend class CollisionManager;

private:
	Vector2 size;
	Vector2 position;    //碰撞箱的中心坐标
	bool enabled = true;  //当前碰撞箱是否启动碰撞检测
	std::function<void()> on_collide;
	CollisionLayer layer_src = CollisionLayer::None; //当前所处的碰撞层
	CollisionLayer layer_dst = CollisionLayer::None;  //与之碰撞的目标层

private:
	CollisionBox() = default;
	~CollisionBox() = default;

public:

	void set_enabled(bool flag)
	{
		enabled = flag;
	}

	void set_layer_src(CollisionLayer layer)
	{
		layer_src = layer;
	}

	void set_layer_dst(CollisionLayer layer)
	{
		layer_dst = layer;
	}

	void set_on_collide(std::function<void()> on_collide)
	{
		this->on_collide = on_collide;
	}

	void set_size(const Vector2& size)
	{
		this->size = size;
	}

	const Vector2& get_size() const
	{
		return size;
	}

	void set_position(const Vector2& position)
	{
		this->position = position;
	}
};


#endif //!COLLISION_BOX_H_
