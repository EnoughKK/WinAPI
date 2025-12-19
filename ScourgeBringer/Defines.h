#pragma once

#define		WINCX 1280
#define		WINCY 720

#define		PURE = 0

#define		OBJ_NOEVENT  0
#define		OBJ_DEAD     1
#define     CHANGE_SCENE 2

#define PI (float)3.141592
#define DGREE45 (float)3.141592 / 4.f
#define DGREE90 (float)3.141592 / 2.f

#define SPEEDSYNC 1.f  //3.3f
#define ACCSYNC  1.f   //0.8f

#define DECLARE_SINGLE(classname)				\
private:										\
	classname() { }								\
public:											\
	static classname* GetInstance()				\
	{											\
		static classname s_instance;			\
												\
		return &s_instance;						\
	}

#define GET_SINGLE(classname) classname::GetInstance()

template<typename T>
void Safe_Delete(T& p)
{
	if (p)
	{
		delete p;
		p = nullptr;
	}
}