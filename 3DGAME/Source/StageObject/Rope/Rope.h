#pragma once
#include "../StageObject.h"

class CollisionAABB;

// ロープクラス
class Rope : public StageObject
{
public:
	Rope() = default;
	virtual ~Rope() = default;

	void Start() override;
	StageObject* Clone() override;

	bool IsOcclusionTarget() override { return true; }
	bool IsCameraCollisionTarget() const override { return true; }
};
