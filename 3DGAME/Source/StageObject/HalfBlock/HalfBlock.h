#pragma once
#include "../StageObject.h"

class CollisionAABB;

// è∞ÉNÉâÉX
class HalfBlock : public StageObject
{
public:
	HalfBlock() = default;
	virtual ~HalfBlock() = default;

	void Start() override;
	StageObject* Clone() override;

	bool IsOcclusionTarget() override { return true; }
	bool IsCameraCollisionTarget() const override { return true; }
};
