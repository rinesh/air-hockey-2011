#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"

#include "SimpleAudioEngine.h"

#define BLEND_LAYERS 3

///Fonts
#define FNT_MSG "fonts/msg.fnt"
#define FNT_TITLE "fonts/title.fnt"
#define FNT_NUMBERS "fonts/numbers.fnt"

#define SND_GAME_MUSIC "cyclicBGM.mp3"
#define SND_CUBE_POP_SFX "cubepop.mp3"
#define SND_LOOSE_LIFE_SFX "GameOver.mp3"
#define SND_GAME_OVER_SFX "GameOver.mp3"
#define SND_BUTTON_SFX "button_click.mp3"

using namespace cocos2d;
class InGameMenu;

class Game : public cocos2d::CCLayer
{
	typedef cocos2d::CCLayer super;

public:
	virtual ~Game();

    // Here's a difference. Method 'init' in cocos2d-x returns bool, instead of returning 'id' in cocos2d-iphone
    virtual bool init();  

    // there's no 'id' in cpp, so we recommand to return the exactly class pointer
    static cocos2d::CCScene* scene();
    
	static int m_first;

	virtual void onEnter();
	virtual void onExit();

	virtual void update(ccTime dt);

	virtual void registerWithTouchDispatcher();
    virtual bool ccTouchBegan(CCTouch *touch, CCEvent * pEvent);
	virtual void ccTouchMoved(CCTouch* touch, CCEvent* pEvent);
	virtual void ccTouchEnded(CCTouch* touch, CCEvent* pEvent);

    // a selector callback
    virtual void menuCloseCallback(CCObject* pSender);
	virtual void menuLife(CCObject* pSender);

    // implement the "static node()" method manually
    LAYER_NODE_FUNC(Game);

	CCLabelBMFont* m_scoreLabel;
	CCLabelBMFont* m_scoreText;
	CCLabelBMFont* m_scoreAddText;
	CCFiniteTimeAction* m_scoreAddMove;
	CCFadeTo* m_scoreAddFade;

	CCLabelBMFont* m_msg;
	CCLabelBMFont* m_bestScoreLabel;
	CCLabelBMFont* m_bestScoreText;
	CCMenu* m_pMenu;
	CCMenu* m_lifeLocked;
	CCMenuItem* m_unlockItem;

	InGameMenu* m_inGameMenu;

	typedef enum STATES
	{
		e_initial,
		e_game,
		e_pause,
		e_end
	}E_STATES;

	void SetState(E_STATES state)
	{
		m_state = state;
	}
    
    E_STATES GetState()
	{
		return m_state;
	}

	struct CubeData: public CCObject
	{
		CubeData(float speed_)
		{
			CCObject();
			speed = speed_;
			//CCLOG("speed: %f", speed);
		}
		float speed;
		float angularspeed;
		CCRotateBy* rotation;

		CCSprite* emitter;
		CCScaleBy* scale;
		CCRotateBy* rotate;
		CCFadeTo* fade;
	};


	void Break(CCSprite* pSprite);
	void setCubeRandomly(CCSprite* pSprite);

	E_STATES m_state;

	int m_score;
	int m_life;
	float m_radius;
	float m_velocity;
	bool m_pressed;
	float m_min;
	float m_max;
	float m_maxCubeSpeed;
	float m_maxSpeedCnt;
	int m_angle;
	int m_hue;
    int m_rotDir;
	///////
	CCSprite* m_name;
	CCSprite* m_bg;
	CCSprite* m_tri;
	CCSprite* m_circle;
	CCSprite* m_circleTrail[BLEND_LAYERS];
	CCArray* m_cubes;
	CCArray* m_lifeSprites;
	
	CCPoint m_prevPos[BLEND_LAYERS];
	int circleTrailCnt;

	//Tint
	void TintComplete();
	void CircleTrail();
	void AddScore();
	void GameOver();
};

#endif  // __Game_SCENE_H__