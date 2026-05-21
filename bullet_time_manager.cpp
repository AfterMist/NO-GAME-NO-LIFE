#include "bullet_time_manager.h"

#include<graphics.h>

BulletTimeManager* BulletTimeManager::manager = nullptr;

BulletTimeManager* BulletTimeManager::instance()
{
	if (!manager)
		manager = new BulletTimeManager();

	return manager;
}

void BulletTimeManager::post_process()
{
	DWORD* buffer = GetImageBuffer();
	int width = getwidth();
	int height = getheight();
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int idx = y * width + x;
			DWORD color = buffer[idx];
			BYTE r = (BYTE)(GetBValue(color) * lerp(1.0f, DST_COLOR_FACTOR, progress));
			BYTE g = (BYTE)(GetGValue(color) * lerp(1.0f, DST_COLOR_FACTOR, progress));
			BYTE b = (BYTE)(GetGValue(color) * lerp(1.0f, DST_COLOR_FACTOR, progress));
			buffer[idx] = BGR(RGB(r, g, b)) | (((DWORD)(BYTE)(255)) << 24);
		}
	}
}

void BulletTimeManager::set_status(Status status)
{
	this->status = status;
}

float BulletTimeManager::on_update(float delta)
{
	float delta_progress = SPEED_PROGRESS * delta;
	progress += delta_progress * (status == Status::entering ? 1 : -1);

	if (progress < 0) progress = 0;
	if (progress > 1.0f) progress = 1.0f;

	return delta * lerp(1.0f, DST_DELTA_FACTOR, progress);
}

BulletTimeManager::BulletTimeManager() = default;
BulletTimeManager::~BulletTimeManager() = default;