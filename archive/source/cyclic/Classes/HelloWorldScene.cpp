#include "HelloWorldScene.h"
#include "GameScene.h"
//#include "Common.h"

using namespace cocos2d;

CCScene* HelloWorld::scene()
{
    CCScene * scene = NULL;
    do 
    {
        // 'scene' is an autorelease object
        scene = CCScene::node();
        CC_BREAK_IF(! scene);

        // 'layer' is an autorelease object
        HelloWorld *layer = HelloWorld::node();
        CC_BREAK_IF(! layer);

        // add layer as a child to scene
        scene->addChild(layer);
    } while (0);

    // return the scene
    return scene;
}

// on "init" you need to initialize your instance
bool HelloWorld::init()
{
    bool bRet = false;
    do 
    {
        //////////////////////////////////////////////////////////////////////////
        // super init first
        //////////////////////////////////////////////////////////////////////////

        CC_BREAK_IF(! CCLayer::init());

        //////////////////////////////////////////////////////////////////////////
        // add your codes below...
        //////////////////////////////////////////////////////////////////////////

        // 1. Add a menu item with "X" image, which is clicked to quit the program.

        // Create a "close" menu item with close icon, it's an auto release object.
        CCMenuItemImage *pCloseItem = CCMenuItemImage::itemFromNormalImage(
            "CloseNormal.png",
            "CloseSelected.png",
            this,
            menu_selector(HelloWorld::menuCloseCallback));
        CC_BREAK_IF(! pCloseItem);

        // Place the menu item bottom-right conner.
        pCloseItem->setPosition(ccp(CCDirector::sharedDirector()->getWinSize().width - 20, 20));

        // Create a menu with the "close" menu item, it's an auto release object.
        CCMenu* pMenu = CCMenu::menuWithItems(pCloseItem, NULL);
        pMenu->setPosition(CCPointZero);
        CC_BREAK_IF(! pMenu);

        // Add the menu to HelloWorld layer as a child layer.
        //this->addChild(pMenu, 1);

        CCSprite* pSprite = CCSprite::spriteWithFile("splash.png");
        CC_BREAK_IF(! pSprite);

		CCSize size = CCDirector::sharedDirector()->getWinSize();

        // Place the sprite on the center of the screen
        pSprite->setPosition(ccp(size.width/2, size.height/2));

        // Add the sprite to HelloWorld layer as a child layer.
		this->addChild(pSprite, 0);

		srand ( time(0) );

		setIsTouchEnabled(true);

		// preload background music and effect
		//CocosDenshion::SimpleAudioEngine::sharedEngine()->preloadBackgroundMusic( CCFileUtils::fullPathFromRelativePath(SND_MENU_MUSIC) );
		CocosDenshion::SimpleAudioEngine::sharedEngine()->preloadBackgroundMusic( CCFileUtils::fullPathFromRelativePath(SND_GAME_MUSIC) );

		CocosDenshion::SimpleAudioEngine::sharedEngine()->preloadEffect( CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX) );
		CocosDenshion::SimpleAudioEngine::sharedEngine()->preloadEffect( CCFileUtils::fullPathFromRelativePath(SND_CUBE_POP_SFX) );
		CocosDenshion::SimpleAudioEngine::sharedEngine()->preloadEffect( CCFileUtils::fullPathFromRelativePath(SND_LOOSE_LIFE_SFX) );
		CocosDenshion::SimpleAudioEngine::sharedEngine()->preloadEffect( CCFileUtils::fullPathFromRelativePath(SND_GAME_OVER_SFX) );

		if(!CCUserDefault::sharedUserDefault()->getBoolForKey("Music",true))
		{
			CocosDenshion::SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
			CocosDenshion::SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(0.0f);
		//}

		//if(!CCUserDefault::sharedUserDefault()->getBoolForKey("SFX",true))
		//{
			CocosDenshion::SimpleAudioEngine::sharedEngine()->pauseAllEffects();
			CocosDenshion::SimpleAudioEngine::sharedEngine()->setEffectsVolume(0.0f);
		}
		
        bRet = true;
    } while (0);

    return bRet;
}

void HelloWorld::registerWithTouchDispatcher()
{
	CCTouchDispatcher::sharedDispatcher()->addTargetedDelegate(this, kCCMenuTouchPriority+1, true);
}

bool HelloWorld::ccTouchBegan(CCTouch *touch, CCEvent * pEvent)
{
	CCDirector::sharedDirector()->pushScene(Game::scene());
	//CCDirector::sharedDirector()->replaceScene(CCTransitionFade::transitionWithDuration(2.0, Game::scene(), ccWHITE));
	return true;
}

void HelloWorld::menuCloseCallback(CCObject* pSender)
{
    // "close" menu item clicked
    //CCDirector::sharedDirector()->end();
}

