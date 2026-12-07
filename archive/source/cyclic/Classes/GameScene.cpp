#include "GameScene.h"
#include "InGameMenuNode.h"
#include "Stats.h"
#include <cmath>

#define NUM_CUBES 20
#define ROT_SPEED 100.0f

#define BALL_VEL_UP 300.0f
#define BALL_VEL_DOWN 200.0f

#define golden_ratio_conjugate 0.618033988749895

//#define HSVCOLOR(sat) hsv hsvCol = {random_in_range(0,360), sat, CCRANDOM_0_1()};
//
#define HSVCOLOR(sat) \
	m_hue += (360 * 0.618033988749895); \
	m_hue %= 360; \
	hsv hsvCol = {m_hue, sat, 0.5};

#define HSVBG hsv hsvC = {random_in_range(0,360), 0.1, 1.0};

int Game::m_first = 1;

/* Would like a semi-open interval [min, max) */
int random_in_range (unsigned int min, unsigned int max)
{
	int base_random = rand(); /* in [0, RAND_MAX] */
	if (RAND_MAX == base_random) return random_in_range(min, max);
	/* now guaranteed to be in [0, RAND_MAX) */
	int range       = max - min,
		remainder   = RAND_MAX % range,
		bucket      = RAND_MAX / range;
	/* There are range buckets, plus one smaller interval
	within remainder of RAND_MAX */
	if (base_random < RAND_MAX - remainder) {
		return min + base_random/bucket;
	} else {
		return random_in_range (min, max);
	}
}

// H	r
// S	g
// V	b

typedef struct 
{
	double r;       // percent
	double g;       // percent
	double b;       // percent
} rgb;

typedef struct {
	double h;       // angle in degrees
	double s;       // percent
	double v;       // percent
} hsv;

rgb hsv2rgb(hsv in)
{
	double      hh, p, q, t, ff;
	long        i;
	rgb         out;

	if(in.s <= 0.0) {       // < is bogus, just shuts up warnings
		if(isnan(in.h)) {   // in.h == NAN
			out.r = in.v;
			out.g = in.v;
			out.b = in.v;
			return out;
		}
		// error - should never happen
		out.r = 0.0;
		out.g = 0.0;
		out.b = 0.0;
		return out;
	}
	hh = in.h;
	if(hh >= 360.0) hh = 0.0;
	hh /= 60.0;
	i = (long)hh;
	ff = hh - i;
	p = in.v * (1.0 - in.s);
	q = in.v * (1.0 - (in.s * ff));
	t = in.v * (1.0 - (in.s * (1.0 - ff)));

	switch(i) {
	case 0:
		out.r = in.v;
		out.g = t;
		out.b = p;
		break;
	case 1:
		out.r = q;
		out.g = in.v;
		out.b = p;
		break;
	case 2:
		out.r = p;
		out.g = in.v;
		out.b = t;
		break;

	case 3:
		out.r = p;
		out.g = q;
		out.b = in.v;
		break;
	case 4:
		out.r = t;
		out.g = p;
		out.b = in.v;
		break;
	case 5:
	default:
		out.r = in.v;
		out.g = p;
		out.b = q;
		break;
	}
	return out;     
}



CCScene* Game::scene()
{
	CCScene * scene = NULL;
	do 
	{
		// 'scene' is an autorelease object
		scene = CCScene::node();
        scene->setTag(1);
		CC_BREAK_IF(! scene);

		// 'layer' is an autorelease object
		Game *layer = Game::node();
		layer->setTag(1);
		CC_BREAK_IF(! layer);

		// add layer as a child to scene
		scene->addChild(layer);
	} while (0);

	// return the scene
	return scene;
}

// on "init" you need to initialize your instance
bool Game::init()
{
	bool bRet = false;
	do 
	{
		CC_BREAK_IF(! CCLayer::init());

		CCSize size = CCDirector::sharedDirector()->getWinSize();

		CCMenuItemImage *pCloseItem = CCMenuItemImage::itemFromNormalImage(
			"CloseNormal.png",
			"CloseSelected.png",
			this,
			menu_selector(Game::menuCloseCallback));
		CC_BREAK_IF(! pCloseItem);

		pCloseItem->setPosition(ccp(size.width-20, size.height-55));

		// Create a menu with the "close" menu item, it's an auto release object.
		m_pMenu = CCMenu::menuWithItems(pCloseItem, NULL);
		m_pMenu->setPosition(CCPointZero);
		CC_BREAK_IF(! m_pMenu);

		// Add the menu to Game layer as a child layer.
		this->addChild(m_pMenu, 10);

		m_bg = CCSprite::spriteWithFile("gamebg.png");
		CC_BREAK_IF(! m_bg);
		m_bg->setPosition(ccp(size.width/2, size.height/2));
		HSVBG
		rgb rgbC = hsv2rgb(hsvC);
		ccColor3B col3 = ccc3(rgbC.r*255, rgbC.g*255, rgbC.b*255);
		//m_bg->setColor( col3 );
		//TintComplete();

		this->addChild(m_bg, 0);

		////////////////////////////////////////////
		m_tri = CCSprite::spriteWithFile("tri.png");
		CC_BREAK_IF(!m_tri);
		m_tri->setPosition(ccp(size.width/2, size.height/2+6));
		m_tri->setColor( ccc3( 0, 255, 0 ) );
		this->addChild(m_tri, 2);

		CCSpriteBatchNode* spriteBatchCircle = CCSpriteBatchNode::batchNodeWithFile("circle.png", BLEND_LAYERS+1);

		m_circle = CCSprite::spriteWithFile("circle.png");
		CC_BREAK_IF(!m_circle);
		m_circle->setPosition(ccp(size.width/2+42.0f, size.height/2));
		spriteBatchCircle->setPosition(CCPointZero);
		spriteBatchCircle->addChild(m_circle, 2);

		for(int i = 0; i<BLEND_LAYERS; i++)
		{
			m_circleTrail[i] = CCSprite::spriteWithFile("circle.png");
			CC_BREAK_IF(!m_circleTrail[i]);
			m_circleTrail[i]->setPosition(ccp(size.width/2+42.0f, size.height/2));
			spriteBatchCircle->addChild(m_circleTrail[i], 2);
			m_prevPos[i] = ccp(size.width/2+42.0f, size.height/2);
		}
		this->addChild(spriteBatchCircle, 2);

		CCSpriteBatchNode* spriteBatchCube = CCSpriteBatchNode::batchNodeWithFile("cube.png", NUM_CUBES);
		CCSpriteBatchNode* spriteBatchEmit = CCSpriteBatchNode::batchNodeWithFile("stars.png", NUM_CUBES);

		m_cubes = CCArray::arrayWithCapacity(NUM_CUBES);
		m_cubes->retain();

		m_hue = random_in_range(0,360);
		m_maxCubeSpeed = 0;

		CCPoint pos = m_tri->getPosition();
		for(int i=0; i<NUM_CUBES; i++)
		{
			CCSprite* pSprite = CCSprite::spriteWithFile("cube.png");
			CC_BREAK_IF(!pSprite);
			float r = random_in_range(120,300);
			float ang = -CC_DEGREES_TO_RADIANS(random_in_range(0,360));
			float X = r * cos(ang);
			float Y = r * sin(ang);
			pSprite->setPosition(ccp(X+pos.x, Y+pos.y));

			CubeData* cube = new CubeData(random_in_range(5,15));
			pSprite->setUserData(cube);
			
			if(cube->speed > m_maxCubeSpeed)
			{
				m_maxCubeSpeed = cube->speed;
			}

			float sat = 0.7f + ( (cube->speed-5.0f) * 0.015 );
			HSVCOLOR(sat)
			rgb rgbCol = hsv2rgb(hsvCol);
			ccColor3B col3 = ccc3(rgbCol.r*255, rgbCol.g*255, rgbCol.b*255);
			pSprite->setColor( col3 );

			CCSprite* emitter = CCSprite::spriteWithFile("stars.png");
			emitter->setColor( col3 );
			emitter->setPosition(pSprite->getPosition());
			emitter->setOpacity(0);

			cube->scale = CCScaleBy::actionWithDuration(0.5f, 1.5f);
			cube->rotate = CCRotateBy::actionWithDuration(0.5, 10.0f);
			cube->fade = CCFadeTo::actionWithDuration(0.8, 0.0f);
			cube->scale->retain();
			cube->rotate->retain();
			cube->fade->retain();

			spriteBatchEmit->addChild(emitter,3);
			cube->emitter = emitter;

			cube->angularspeed = 2.0f - ( (cube->speed-5.0f) * 0.05f );
			cube->rotation = CCRotateBy::actionWithDuration(cube->angularspeed, 360);
			CCRepeatForever *repeat = CCRepeatForever::actionWithAction( cube->rotation );
			pSprite->runAction(repeat);

			spriteBatchCube->addChild(pSprite, 1);
			m_cubes->addObject(pSprite);
		}

		spriteBatchCube->setPosition(CCPointZero);
		this->addChild(spriteBatchCube, 1);
		spriteBatchEmit->setPosition(CCPointZero);
		this->addChild(spriteBatchEmit, 3);

		/////////////////////////////////////

		CCSprite* pSprite = CCSprite::spriteWithFile("gamebg.png", CCRectMake(0, 0, 320, 74) );
		CC_BREAK_IF(! pSprite);
		pSprite->setPosition(ccp(size.width/2, size.height - 37));
		this->addChild(pSprite, 2);

		pSprite = CCSprite::spriteWithFile("gamebg.png", CCRectMake(0, 394, 320, 86));
		CC_BREAK_IF(! pSprite);
		pSprite->setPosition(ccp(size.width/2, 43));
		this->addChild(pSprite, 2);

		m_name = CCSprite::spriteWithFile("name.png");
		CC_BREAK_IF(! m_name);
		m_name->setPosition(ccp(size.width/2, size.height-24));
		this->addChild(m_name, 2);
		m_name->setOpacity(25);

		/////HUD
		m_scoreAddText = CCLabelBMFont::labelWithString("0", FNT_NUMBERS);
		m_scoreAddText->setColor( ccBLACK );
		m_scoreAddText->setIsVisible(false);
		m_scoreAddText->setOpacity(0);
		addChild(m_scoreAddText, 5);
		m_scoreAddText->setPosition( ccp(-200, -200.0f)  );
		m_scoreAddText->setAnchorPoint( ccp(0.5f, 0.5f) );
		m_scoreAddMove = CCMoveBy::actionWithDuration( 0.5f, ccp(0.0f, 20.0f) );
		m_scoreAddFade = CCFadeTo::actionWithDuration(0.5f, 0);
		//m_scoreAddMove = CCSequence::actions( scoreAdd, CCCallFunc::actionWithTarget(this, callfunc_selector(Game::AddScore)), NULL );
		m_scoreAddMove->retain();
		m_scoreAddFade->retain();
		m_scoreAddText->runAction(m_scoreAddMove);

		//m_scoreLabel = CCLabelBMFont::labelWithString("Score", FNT_NUMBERS);
		//m_scoreLabel->setColor( ccBLACK );
		//addChild(m_scoreLabel, HUD_LAYER);
		//m_scoreLabel->setPosition( ccp(size.width/2.0f-30, size.height-60.0f) );
		//m_scoreLabel->setAnchorPoint( ccp(0.5f, 0.5f) );

		m_scoreText = CCLabelBMFont::labelWithString("0", FNT_NUMBERS);
		m_scoreText->setColor( ccBLUE );
		addChild(m_scoreText, 5);
		m_scoreText->setPosition( ccp(size.width/2.0f, size.height-60.0f)  );
		m_scoreText->setAnchorPoint( ccp(0.5f, 0.5f) );

		m_msg = CCLabelBMFont::labelWithString("Touch to begin", FNT_MSG);
		m_msg->setAlignment(CCTextAlignmentCenter);
		m_msg->setIsVisible(false);
		this->addChild(m_msg, 5);
		m_msg->setPosition( ccp(size.width/2.0f, size.height/2-100.0f) );
		m_msg->setAnchorPoint( ccp(0.5f, 0.5f) );

		if(m_first)
		{
			m_msg->setIsVisible(true);
		}

		m_bestScoreLabel = CCLabelBMFont::labelWithString("Best Score", FNT_MSG);
		m_bestScoreLabel->setAlignment(CCTextAlignmentCenter);
		m_bestScoreLabel->setIsVisible(false);
		this->addChild(m_bestScoreLabel, 5);
		m_bestScoreLabel->setPosition( ccp(size.width/2.0f, size.height-120.0f) );
		m_bestScoreLabel->setAnchorPoint( ccp(0.5f, 0.5f) );

		char str[20];
		sprintf(str, "%d", Stats::GetBest());
		m_bestScoreText = CCLabelBMFont::labelWithString(str, FNT_NUMBERS);
		m_bestScoreText->setColor( ccBLUE );
		m_bestScoreText->setAlignment(CCTextAlignmentCenter);
		m_bestScoreText->setIsVisible(false);
		this->addChild(m_bestScoreText, 5);
		m_bestScoreText->setPosition( ccp(size.width/2.0f, size.height-150.0f) );
		m_bestScoreText->setAnchorPoint( ccp(0.5f, 0.5f) );

		/////////////////
		m_life = 5;

		m_lifeSprites = CCArray::arrayWithCapacity(10);
		m_lifeSprites->retain();
		CCPoint poslife(16.0f, size.height-20.0f);
		int i=0;
		
		m_lifeLocked = CCMenu::node();
		m_lifeLocked->setPosition(CCPointZero);
		CC_BREAK_IF(! m_lifeLocked);
		// Add the menu to Game layer as a child layer.
		this->addChild(m_lifeLocked, 10);
		for(i=0; i<10-m_life; i++)
		{
			CCMenuItemImage *pLifeItem = CCMenuItemImage::itemFromNormalImage(
				"life_locked_normal.png",
				"life_locked_selected.png",
				this,
			menu_selector(Game::menuLife));
			CC_BREAK_IF(! pLifeItem);

			pLifeItem->setPosition(poslife);

			m_lifeLocked->addChild(pLifeItem,0);
			poslife.x += 32.0f;
		}

		CCMenuItemImage *m_unlockItem = CCMenuItemImage::itemFromNormalImage(
			"unlock_normal.png",
			"unlock_selected.png",
			this,
			menu_selector(Game::menuLife));
		CC_BREAK_IF(! m_unlockItem);
		m_unlockItem->setPosition(ccp(-20, size.height-55));
		m_lifeLocked->addChild(m_unlockItem,0);

		for(; i<10; i++)
		{
			CCSprite* pSprite = CCSprite::spriteWithFile("life.png");
			CC_BREAK_IF(!pSprite);
			pSprite->setPosition(poslife);
			this->addChild(pSprite, 5);
			m_lifeSprites->addObject(pSprite);
			poslife.x += 32.0f;
		}
		////////////////////////////////////////////////////////

		m_inGameMenu = InGameMenu::InGameMenuWithGame(this);
		m_inGameMenu->setPosition( ccp(-size.width/2.0f, -size.height/2.0f) );
		this->addChild(m_inGameMenu, 10);

		m_min=220.0f; m_max=300.0f;
		m_angle = random_in_range(0, 360);

		m_state = Game::e_game;
		if(m_first)
		{
			m_state = Game::e_initial;
			m_pMenu->setIsVisible(false);
		}
		m_score = 0;
		m_pressed = false;
		m_radius = 42.0f;
		m_velocity = 0.0f;
		circleTrailCnt = 0;
		m_maxSpeedCnt = 0;
        m_rotDir = 1;
		setIsTouchEnabled(true);
		scheduleUpdate();

		bRet = true;
		
		if(!m_first)
		{
			CocosDenshion::SimpleAudioEngine::sharedEngine()->playBackgroundMusic(
				std::string(CCFileUtils::fullPathFromRelativePath(SND_GAME_MUSIC)).c_str(), true);
		}
	} while (0);

	m_first = 0;
	return bRet;
}

Game::~Game()
{
	for(int i=0; i<NUM_CUBES; i++)
	{
		CubeData* cube = (CubeData*)((CCSprite*)m_cubes->objectAtIndex(i))->getUserData();
		cube->scale->release();
		cube->rotate->release();
		cube->fade->release();
		delete cube;
	}
	m_cubes->release();
	m_lifeSprites->release();
	m_scoreAddMove->release();
	m_scoreAddFade->release();
}

void Game::onEnter()
{	
	super::onEnter();
}

void Game::onExit()
{	
	super::onExit();
}

void Game::registerWithTouchDispatcher()
{
	CCTouchDispatcher::sharedDispatcher()->addTargetedDelegate(this, kCCMenuTouchPriority+1, false);
}

bool Game::ccTouchBegan(CCTouch* touch, CCEvent* pEvent)
{
	if(m_state == Game::e_initial)
	{
		m_state = Game::e_game;
		m_msg->setIsVisible(false);
		m_pMenu->setIsVisible(true);

		CocosDenshion::SimpleAudioEngine::sharedEngine()->playBackgroundMusic(
				std::string(CCFileUtils::fullPathFromRelativePath(SND_GAME_MUSIC)).c_str(), true);
	}

	//if(m_state == Game::e_end)
	//{
	//	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::transitionWithDuration(2.0, Game::scene(), ccWHITE));
	//}

	if(m_state!=Game::e_game)
	{
		return true;
	}

	m_pressed = true;

	/*CCPoint point = touch->locationInView();
	point = CCDirector::sharedDirector()->convertToGL( point );
    if(point.x > CCDirector::sharedDirector()->getWinSize().width/2)
    {
        m_rotDir = 1;
    }
    else
    {
        m_rotDir = -1;
    }*/

	return true;
}

void Game::ccTouchMoved(CCTouch* touch, CCEvent* pEvent)
{
}

void Game::ccTouchEnded(CCTouch* touch, CCEvent* pEvent)
{
	if(m_state!=Game::e_game)
		return;

	m_pressed = false;
}

void Game::update(ccTime dt)
{
	float rot = m_tri->getRotation();
	CCPoint pos = m_tri->getPosition();
	m_tri->setRotation(rot+(m_rotDir*ROT_SPEED)*dt);

	if(m_pressed)
	{
		m_radius += BALL_VEL_UP * dt;
	}
	else
	{
		m_radius -= BALL_VEL_DOWN * dt;
	}

	if(m_radius > 140.0f)
	{
		m_radius = 140.0f;
	}
	if(m_radius < 40.0f)
	{
		m_radius = 40.0f;
	}

	float theta = -CC_DEGREES_TO_RADIANS(rot);
	float X = m_radius * cos(theta) + pos.x;
	float Y = m_radius * sin(theta) + pos.y;
	m_circle->setPosition(ccp(X,Y));

	static float r1 = m_circle->getContentSize().width/2.0f;
	static float r2 = ((CCSprite*)m_cubes->objectAtIndex(0))->getContentSize().width/2.0f;

	CircleTrail();

	if(m_state!=Game::e_game)
		return;

	//Move cubes
	int score = 0; int insideCnt = 0;
	for(int i=0; i<(int)m_cubes->count(); i++)
	{
		CCSprite* pSprite = (CCSprite*)m_cubes->objectAtIndex(i);
		CCPoint dir = ccpNormalize( ccpSub(m_tri->getPosition(), pSprite->getPosition()) );
		float cubeSpeed = ((CubeData*)pSprite->getUserData())->speed;
		CCPoint add = ccpMult(dir, cubeSpeed*dt);
		pSprite->setPosition( ccpAdd(pSprite->getPosition(), add) );

		//check collision
		float dist = ccpDistance(m_circle->getPosition(), pSprite->getPosition());
		bool hit = false;
		if(dist <= r1+r2)
		{
			hit = true;
			score++;
			Break(pSprite);
		}

		dist = ccpDistance(m_tri->getPosition(), pSprite->getPosition());
		if(dist <= m_min)
		{
			insideCnt++;
		}
		if(cubeSpeed>=25)
		{
			m_maxSpeedCnt++;
		}

		///Reset cube
		if( hit || ccpFuzzyEqual(pSprite->getPosition(), m_tri->getPosition(), 10.0f) )
		{
			if(!hit)
			{
				m_tri->setColor( pSprite->getColor() );
				m_life--;
				CCActionInterval* blink = CCBlink::actionWithDuration(1, 10);
				CCActionInterval* fade = CCFadeOut::actionWithDuration(1.2f);
				CCSprite* lifeSprite = (CCSprite*)m_lifeSprites->objectAtIndex(m_life);
				lifeSprite->runAction(blink);
				lifeSprite->runAction(fade);
				CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_LOOSE_LIFE_SFX)).c_str());
				if(m_life<=0)
				{
					GameOver();
				}
			}
			setCubeRandomly(pSprite);
		}
	}

	//m_min = 200 + (m_maxCubeSpeed - 10)*5;
	m_max = 300 + ((m_maxCubeSpeed - 15)*5) + (insideCnt*10);
	CCLOG("");
	CCLOG("Inside:%d",insideCnt);
	CCLOG("MaxSpeed:%f",m_maxCubeSpeed);
	//CCLOG("Min:%f",m_min);
	CCLOG("Max:%f",m_max);

	if(score)
	{
		m_score += score;
		char str[20];
		sprintf(str, "%d",m_score);
		m_scoreText->setString(str);
		if(0 && m_scoreAddMove->isDone() && score>1)
		{
			sprintf(str, "+%d",score);
			m_scoreAddText->setString(str);
			m_scoreAddText->setIsVisible(true);
			m_scoreAddText->setOpacity(255);
			m_scoreAddText->setPosition(m_circle->getPosition());
			m_scoreAddText->runAction(m_scoreAddMove);
			m_scoreAddText->runAction(m_scoreAddFade);
		}
	}
}

void Game::setCubeRandomly(CCSprite* pSprite)
{
	float r = random_in_range(m_min, m_max);
	m_angle += 18;
	m_angle %= 360; 
	float ang = m_angle;//-CC_DEGREES_TO_RADIANS( random_in_range(0, 360) );
	float X = r * cos(ang);
	float Y = r * sin(ang);
	CCPoint pos = m_tri->getPosition();
	pSprite->setPosition(ccp(X+pos.x, Y+pos.y));

	//pSprite->setColor( ccc3( random_in_range(0,255), random_in_range(0,255), random_in_range(0,255) ) );
	CubeData* cube = (CubeData*)pSprite->getUserData();
	float* cubeSpeed = &(cube->speed);

	float sat = 0.7f + ( (cube->speed-5.0f) * 0.015 );
	HSVCOLOR(sat)
	rgb rgbCol = hsv2rgb(hsvCol);
	//CCLOG("%d %d %d",rgbCol.r*255, rgbCol.g*255, rgbCol.b*255);
	ccColor3B col3 = ccc3(rgbCol.r*255, rgbCol.g*255, rgbCol.b*255);
	pSprite->setColor( col3 );
	//m_tri->setColor( col3 );

	if(*cubeSpeed<25.0f)
	{
		*cubeSpeed += random_in_range(1,3);
		//CCLOG("speed: %f", *cubeSpeed);
		cube->angularspeed = 2.0f - ( (*cubeSpeed-5.0f) * 0.05f );
		cube->rotation->setDuration(cube->angularspeed);
	}
	
	if(*cubeSpeed>m_maxCubeSpeed)
	{
		m_maxCubeSpeed = *cubeSpeed;
	}
}


void Game::Break(CCSprite* pSprite)
{
	CubeData* cube = (CubeData*)pSprite->getUserData();
	ccColor3B col3 = pSprite->getColor();

	CCSprite* emitter = cube->emitter;
	emitter->setPosition(pSprite->getPosition());
	emitter->setRotation(pSprite->getRotation());
	emitter->setScale(1.0f);
	emitter->setColor( col3 );
	emitter->setOpacity(255);
	emitter->runAction(cube->scale);
	emitter->runAction(cube->rotate);
	emitter->runAction(cube->fade);

	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_CUBE_POP_SFX)).c_str());
}


void Game::CircleTrail()
{
	CCPoint pos = m_circle->getPosition();
	m_prevPos[circleTrailCnt] = pos;

	int opacityStart = 225;

	int opacity = 100;
	int idx = circleTrailCnt+1;
	for(int i=0;i<BLEND_LAYERS; i++)
	{
		if(idx>=BLEND_LAYERS)
		{
			idx = 0;
		}
		m_circleTrail[i]->setOpacity(opacity);
		m_circleTrail[i]->setPosition(m_prevPos[idx]);
		opacity -= 20;
		idx++;
	}

	circleTrailCnt++;
	if(circleTrailCnt>=BLEND_LAYERS)
	{
		circleTrailCnt = 0;
	}
}

void Game::AddScore()
{
	m_scoreAddText->setIsVisible(false);
}

void Game::TintComplete()
{
	HSVBG 
		rgb rgbC = hsv2rgb(hsvC);
	rgbC = hsv2rgb(hsvC);
	CCActionInterval* actionTintTo = CCTintTo::actionWithDuration(5, rgbC.r*255, rgbC.g*255, rgbC.b*255);
	CCFiniteTimeAction*  actionTint = CCSequence::actions( actionTintTo, CCCallFunc::actionWithTarget(this, callfunc_selector(Game::TintComplete)), NULL );
	m_bg->runAction(actionTint);
}

void Game::GameOver()
{
	CocosDenshion::SimpleAudioEngine::sharedEngine()->stopBackgroundMusic();
	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_GAME_OVER_SFX)).c_str());
	CCSize size = CCDirector::sharedDirector()->getWinSize();

	m_state=Game::e_end;
	m_pMenu->setIsVisible(false);
	m_inGameMenu->Show(true);
	//m_name->runAction(CCFadeTo::actionWithDuration(1.0, 255.0f));

	bool newHigh = Stats::SetScore(m_score);

	if(newHigh)
	{
		m_bestScoreLabel->setString("New High Score");
		m_bestScoreLabel->setIsVisible(true);
		CCActionInterval *actionScaleTo = CCScaleTo::actionWithDuration(0.5, 0.3f);
		CCActionInterval *actionScaleToBack = CCScaleTo::actionWithDuration(1.0, 0.6f);
		m_bestScoreLabel->runAction(CCRepeatForever::actionWithAction((CCActionInterval*)CCSequence::actions(actionScaleTo, actionScaleToBack, 
			CCRotateBy::actionWithDuration( 1,  360), NULL)));
	}
	else
	{
		m_bestScoreLabel->setIsVisible(true);
		m_bestScoreText->setIsVisible(true);
        char str[20];
		sprintf(str, "%d", Stats::GetBest());
		m_bestScoreText->setString(str);
	}
}

void Game::menuLife(CCObject* pSender)
{

}

void Game::menuCloseCallback(CCObject* pSender)
{
	if(m_state!=Game::e_game)
		return;

	CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(std::string(CCFileUtils::fullPathFromRelativePath(SND_BUTTON_SFX)).c_str());
	CocosDenshion::SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
	m_state = Game::e_pause;
	m_inGameMenu->Show();
	//CCDirector::sharedDirector()->replaceScene(CCTransitionFade::transitionWithDuration(2.0, Game::scene(), ccWHITE));
	// "close" menu item clicked
	//CCDirector::sharedDirector()->end();
}

