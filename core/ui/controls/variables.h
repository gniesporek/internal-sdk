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
		static inline bool AutoStop = true;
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
		static inline bool AntiAim = true;
		static inline bool FastStop = true;
	};
};
