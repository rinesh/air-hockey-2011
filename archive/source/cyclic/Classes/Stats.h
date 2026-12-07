#ifndef _STATS_H_
#define _STATS_H_


#include "cocos2d.h"
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
#include "ObjCCalls.h"
#endif

using namespace cocos2d;

class Stats
{
public:
	Stats()
	{
	};
	~Stats()
	{
	};

	static std::string m_username;
	static int m_best;
    static bool m_high;

	static void SetCurrentPlayer(char* name)
	{
		m_username = name;
		CCUserDefault::sharedUserDefault()->setIntegerForKey(m_username.c_str(),  1);
	}

	static std::string GetCurrentPlayer()
	{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        if (ObjCCalls::IsCurrentPlayerAuthenticated())
        {
            SetCurrentPlayer(ObjCCalls::GetCurrentPlayerID());
        }
#endif
		return m_username;
	}

	static void LoadValuesFromFile()
	{
		std::string s = GetCurrentPlayer()+"FirstPlay";
		int firstPlay = CCUserDefault::sharedUserDefault()->getIntegerForKey(s.c_str(), 1);
		if(firstPlay)
		{
			CreateFile();
		}
		s = GetCurrentPlayer()+"best";
		m_best = CCUserDefault::sharedUserDefault()->getIntegerForKey(s.c_str(), 0);
	}

	static void CreateFile()
	{
		std::string s = GetCurrentPlayer()+"FirstPlay";
		CCUserDefault::sharedUserDefault()->setIntegerForKey(s.c_str(),  0);
		s = GetCurrentPlayer()+"best";
		CCUserDefault::sharedUserDefault()->setIntegerForKey(s.c_str(),  0);
	}

	static int GetBest()
	{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        if (ObjCCalls::IsCurrentPlayerAuthenticated())
        {
            m_best = (int)ObjCCalls::GetScore("highscores");
        }
        else
#endif
        {
            std::string s = GetCurrentPlayer()+"best";
            m_best = CCUserDefault::sharedUserDefault()->getIntegerForKey(s.c_str());
        }
		return m_best;
	}

	static bool SetScore(int score)
	{
        m_high = false;
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        if (ObjCCalls::IsCurrentPlayerAuthenticated())
        {
            bool high = score > GetBest();
            ObjCCalls::SubmitScore(score, "highscores");
            m_high = high;
            return high;
        }
        else
#endif  // CC_PLATFORM_IOS
		{
            std::string s = GetCurrentPlayer()+"best";
            int bestScore = CCUserDefault::sharedUserDefault()->getIntegerForKey(s.c_str());
            if(score > bestScore)
            {
                CCUserDefault::sharedUserDefault()->setIntegerForKey(s.c_str(), score);
                m_best = score;
                CCUserDefault::sharedUserDefault()->flush();
                m_high = true;
                return true;
            }
        }
		return false;
	}

	static void SetMusicVol(float vol)
	{
		CCUserDefault::sharedUserDefault()->setFloatForKey("MusicVol", vol);
	}

	static void SetSFXVol(float vol)
	{
		CCUserDefault::sharedUserDefault()->setFloatForKey("SFXVol", vol);
	}

	static float GetMusicVol()
	{
		float vol = CCUserDefault::sharedUserDefault()->getFloatForKey("MusicVol",1.0f);
		return vol;
	}

	static float GetSFXVol()
	{
		float vol = CCUserDefault::sharedUserDefault()->getFloatForKey("SFXVol",1.0f);
		return vol;
	}
};

#endif // _USERDEFAULT_TEST_H_
