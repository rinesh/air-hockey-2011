#include "InGameMenuNode.h"
#include "GameScene.h"
#include "Stats.h"
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
#include "ObjCCalls.h"
#endif
//#include "Common.h"

InGameMenu::InGameMenu(void)
{
}

InGameMenu::~InGameMenu(void)
{
}

InGameMenu* InGameMenu::InGameMenuWithGame(Game* game)
{
	InGameMenu* pInGameMenu = new InGameMenu();
	pInGameMenu->init();
	pInGameMenu->autorelease();

	pInGameMenu->m_game = game;
	return pInGameMenu;
}

bool InGameMenu::init()
{	
	CCSize size = CCDirector::sharedDirector()->getWinSize();
	//CCSprite* pSprite = CCSprite::spriteWithFile("imagebg.png");
	//pSprite->setPosition(ccp(size.width/2, size.height/2));
	//pSprite->setIsVisible(false);
	//addChild(pSprite, 0);

	m_PausedText = NULL;
	m_PausedText = CCLabelBMFont::labelWithString("Paused", FNT_MSG);
	//m_PausedText->setAlignment(CCTextAlignmentCenter);
	m_PausedText->setIsVisible(false);
	addChild(m_PausedText);
	m_PausedText->setPosition( ccp(size.width, size.height-70.0f) );
	m_PausedText->setAnchorPoint( ccp(0.5f, 0.5f) );

	CCMenuItemImage *pResumeItem	= CCMenuItemImage::itemFromNormalImage("resume_normal.png", "resume_selected.png", this, menu_selector(InGameMenu::menuResumeCallback));
	pResumeItem->setPosition(ccp(size.width/2, size.height/2-120));

	CCMenuItemImage *pPlayAgainItem = CCMenuItemImage::itemFromNormalImage("restart_normal.png", "restart_selected.png", this, menu_selector(InGameMenu::menuPlayAgainCallback));
	pPlayAgainItem->setPosition(ccp(40, 42));

	CCMenuItemImage *pGameCenterItem= CCMenuItemImage::itemFromNormalImage("gamecenter_normal.png", "gamecenter_selected.png", this, menu_selector(InGameMenu::menuGameCenterCallback));
	pGameCenterItem->setPosition(ccp(120, 42));

	CCMenuItemToggle* pSpriteMusic = CCMenuItemToggle::itemWithTarget( this, menu_selector(InGameMenu::menuToggleCallback), CCMenuItemImage::itemFromNormalImage("soundOn.png", "soundOn.png"), CCMenuItemImage::itemFromNormalImage("soundOff.png", "soundOff.png"),	NULL );
	pSpriteMusic->setPosition(ccp(200, 42));
	pSpriteMusic->setSelectedIndex(CCUserDefault::sharedUserDefault()->getBoolForKey("Music",true)?0:1);

	CCMenuItemImage *pCreditItem	= CCMenuItemImage::itemFromNormalImage("credits_normal.png", "credits_selected.png", this, menu_selector(InGameMenu::menuCreditCallback));
	pCreditItem->setPosition(ccp(280, 42));

	m_pauseMenu = CCMenu::menuWithItems(pResumeItem, pPlayAgainItem, pGameCenterItem, pSpriteMusic, pCreditItem, NULL);
	//pMenu->alignItemsVerticallyWithPadding(20.0f);
	m_pauseMenu->setPosition( ccp(size.width/2.0f, size.height/2.0f) );
	m_pauseMenu->setIsVisible(false);

    addChild(m_pauseMenu, 1);


	//////GameOver
	CCMenuItemImage *pShareItem	= CCMenuItemImage::itemFromNormalImage("share_normal.png", "share_selected.png", this, menu_selector(InGameMenu::menuShareCallback));
	pShareItem->setPosition(ccp(40, 42));

	pPlayAgainItem = CCMenuItemImage::itemFromNormalImage("restart_normal.png", "restart_selected.png", this, menu_selector(InGameMenu::menuPlayAgainCallback));
	pPlayAgainItem->setPosition(ccp(size.width/2, size.height/2-120));

	pGameCenterItem= CCMenuItemImage::itemFromNormalImage("gamecenter_normal.png", "gamecenter_selected.png", this, menu_selector(InGameMenu::menuGameCenterCallback));
	pGameCenterItem->setPosition(ccp(120, 42));

	pSpriteMusic = CCMenuItemToggle::itemWithTarget( this, menu_selector(InGameMenu::menuToggleCallback), CCMenuItemImage::itemFromNormalImage("soundOn.png", "soundOn.png"), CCMenuItemImage::itemFromNormalImage("soundOff.png", "soundOff.png"),	NULL );
	pSpriteMusic->setPosition(ccp(200, 42));
	pSpriteMusic->setSelectedIndex(CCUserDefault::sharedUserDefault()->getBoolForKey("Music",true)?0:1);

	pCreditItem	= CCMenuItemImage::itemFromNormalImage("credits_normal.png", "credits_selected.png", this, menu_selector(InGameMenu::menuCreditCallback));
	pCreditItem->setPosition(ccp(280, 42));

	m_endMenu = CCMenu::menuWithItems(pShareItem, pPlayAgainItem, pGameCenterItem, pSpriteMusic, pCreditItem, NULL);
	//pMenu->alignItemsVerticallyWithPadding(20.0f);
	m_endMenu->setPosition( ccp(size.width/2.0f, size.height/2.0f) );
	m_endMenu->setIsVisible(false);

    addChild(m_endMenu, 1);

	return true;
}

void InGameMenu::onEnter()
{
	super::onEnter();
}

void InGameMenu::onExit()
{
	super::onExit();
}	

void InGameMenu::Show(bool gameover)
{
	/*CCArray* children = getChildren();
    CCNode* pNode;
    CCObject* pObject;
    CCARRAY_FOREACH(children, pObject)
    {
        pNode = (CCNode*)pObject;

        if (! pNode)
        {
            break;
        }
        pNode->setIsVisible(true);
    }*/

	CCSize size = CCDirector::sharedDirector()->getWinSize();
	if(gameover)
	{
		m_PausedText->setString("Game Over");
		m_PausedText->setIsVisible(true);
		m_endMenu->setIsVisible(true);
		m_endMenu->setPosition(ccp(size.width/2.0f, -100.0f));
		//m_endMenu->setRotation(90.0f);
		//m_endMenu->runAction(CCRotateBy::actionWithDuration(2.0, 360-90));
		m_endMenu->runAction(CCMoveTo::actionWithDuration(1.0, ccp(size.width/2.0f, size.height/2)));
	}
	else
	{
		m_PausedText->setIsVisible(true);
		m_pauseMenu->setIsVisible(true);
		m_pauseMenu->setPosition(ccp(size.width/2.0f, -100.0f));
		//m_pauseMenu->setRotation(90.0f);
		//m_pauseMenu->runAction(CCRotateBy::actionWithDuration(1.0, 360-90));
		m_pauseMenu->runAction(CCMoveTo::actionWithDuration(0.5, ccp(size.width/2.0f, size.height/2)));
	}
}

void InGameMenu::Hide()
{
	CCArray* children = getChildren();
    CCNode* pNode;
    CCObject* pObject;
    CCARRAY_FOREACH(children, pObject)
    {
        pNode = (CCNode*)pObject;

        if (! pNode)
        {
            break;
        }
        pNode->setIsVisible(false);
    }
}

void InGameMenu::menuResumeCallback(CCObject* pSender)
{
	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX)).c_str());
	CocosDenshion::SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
	m_game->SetState(Game::e_game);
	Hide();
}

void InGameMenu::menuPlayAgainCallback(CCObject* pSender)
{
	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX)).c_str());
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::transitionWithDuration(2.0, Game::scene(), ccWHITE));
}

void InGameMenu::menuHelpCallback(CCObject* pSender)
{
	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX)).c_str());
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	   //CCDirector::sharedDirector()->pushScene(Video::scene());
#endif  // CC_PLATFORM_IOS
}

void InGameMenu::menuSettingsCallback(CCObject* pSender)
{
	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX)).c_str());
	//CCDirector::sharedDirector()->pushScene(Settings::scene());
}

void InGameMenu::menuMainMenuCallback(CCObject* pSender)
{
	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX)).c_str());
	CCDirector::sharedDirector()->popScene();
}

void InGameMenu::menuGameCenterCallback(CCObject* pSender)
{
    CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX)).c_str());
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    ObjCCalls::ShowLeaderboard();
#endif
}

void InGameMenu::menuShareCallback(CCObject* pSender)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	ObjCCalls::ShareScore(m_game->m_score, Stats::m_high, true);
#endif  // CC_PLATFORM_IOS
}

void InGameMenu::menuCreditCallback(CCObject* pSender)
{

}

void InGameMenu::menuToggleCallback(CCObject* pSender)
{
	bool status = ((CCMenuItemToggle*)pSender)->getSelectedIndex()?0:1;
	//if(pSender->isEqual(InGameMenu::m_pSpriteMusic))
	{
		if(status)
		{
			//Enable music
            CCUserDefault::sharedUserDefault()->setBoolForKey("Music", true);
			CocosDenshion::SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();	
			CocosDenshion::SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(Stats::GetMusicVol());
			CocosDenshion::SimpleAudioEngine::sharedEngine()->setEffectsVolume(Stats::GetSFXVol());
			CocosDenshion::SimpleAudioEngine::sharedEngine()->resumeAllEffects();
			return;
		}
		else
		{
            CCUserDefault::sharedUserDefault()->setBoolForKey("Music", false);
			//Disable music
			CocosDenshion::SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
			CocosDenshion::SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(0.0f);
			CocosDenshion::SimpleAudioEngine::sharedEngine()->pauseAllEffects();
			CocosDenshion::SimpleAudioEngine::sharedEngine()->setEffectsVolume(0.0f);
			return;
		}
	}

}