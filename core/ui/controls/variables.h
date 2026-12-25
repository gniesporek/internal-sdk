#pragma once

class Variables {

public:
	class Assistance {
	public:
		static inline bool Enable = true;
		static inline bool RenderTarget = true;
		static inline bool SilentAim = true;
		static inline bool AutoShoot = true;
		static inline bool SeededHitChance = false;
		static inline bool RollNoSpread = false;
		static inline bool HitChance = true;
		static inline int HitchanceValue = 65;
		static inline int MinimumDamage = 50;
		static inline bool AutoStop = true;
		static inline bool AutoZoom = false;
		static inline std::vector<int> selectedHitboxes{ 0 }; // head
		static inline std::vector<int> selectedSpread{ 0 }; // default
		static inline bool MultiPoint = false;
		static inline int HeadScale = 50;
		static inline int BodyScale = 50;
		static inline bool VisualizePoints = false;
	};

	class AntiAim {
	public:
		static inline bool Enable = false;
		static inline bool PitchAngle = false;
		static inline bool YawAngle = false;
		static inline bool AtTargets = false;
		static inline int PitchAngleMode = 0;
		static inline int YawAngleMode = 0;
	};

	class Visuals {
	public:
		static inline bool Enable = true;
		static inline bool BoundingBox = false;
		static inline bool Name = true;
		static inline bool Health = true;
		static inline bool WeaponText = true;
		static inline bool Skeleton = true;
	};
	class Miscellaneous {
	public:
		static inline bool BunnyHop = true;
		static inline bool FastStop = true;
	};
};
