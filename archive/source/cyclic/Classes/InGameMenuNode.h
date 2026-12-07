#ifndef _INGAME_MENU_H_
#define _INGAME_MENU_H_

#include "cocos2d.h"

using namespace cocos2d;

class Game;

class InGameMenu : public CCNode
{
    typedef CCNode super;
	typedef enum e_state
	{
		closed,
		open
	}state;

	state m_state;

public:
	InGameMenu(void);
	virtual ~InGameMenu(void);

	bool init();
	virtual void onEnter();
	virtual void onExit();

	static InGameMenu* InGameMenuWithGame(Game* game);

	void setGame(Game* game)
	{
		m_game = game;
	}

	void Show(bool gameover=false);
	void Hide();

	// a selector callback
	void menuResumeCallback(CCObject* pSender);
    void menuPlayAgainCallback(CCObject* pSender);
	void menuHelpCallback(CCObject* pSender);
	void menuSettingsCallback(CCObject* pSender);
	void menuMainMenuCallback(CCObject* pSender);
	void menuToggleCallback(CCObject* pSender);
	void menuGameCenterCallback(CCObject* pSender);
	void menuCreditCallback(CCObject* pSender);
	void menuShareCallback(CCObject* pSender);

private:
	CCMenu* m_pauseMenu;
	CCMenu* m_endMenu;

	Game* m_game;
	CCLabelBMFont* m_PausedText;
};


#endif