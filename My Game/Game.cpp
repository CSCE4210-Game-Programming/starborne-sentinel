/// \file Game.cpp
/// \brief Code for the game class CGame.

#include "Game.h"

#include "GameDefines.h"
#include "SpriteRenderer.h"
#include "ComponentIncludes.h"

#include "shellapi.h"

/// Delete the sprite descriptor. The renderer needs to be deleted before this
/// destructor runs so it will be done elsewhere.

CGame::~CGame(){
    delete m_pShipSpriteDesc;
} //destructor

/// Create the renderer and the sprite descriptor load images and sounds, and
/// begin the game.

void CGame::Initialize(){
  m_pRenderer = new LSpriteRenderer(eSpriteMode::Batched2D); 
  m_pRenderer->Initialize(eSprite::Size); 
  LoadImages(); //load images from xml file list
  LoadSounds(); //load the sounds for this game

  BeginGame();
} //Initialize

/* 
Load the specific images needed for this game.This is where `eSprite`
values from `GameDefines.h` get tied to the names of sprite tags in
`gamesettings.xml`. Those sprite tags contain the name of the corresponding
image file. If the image tag or the image file are missing, then the game
should abort from deeper in the Engine code leaving you with an error
message in a dialog box.
*/
void CGame::LoadImages(){  
  m_pRenderer->BeginResourceUpload(); //Start loading resources

  m_pRenderer->Load(eSprite::Background, "background"); 
  m_pRenderer->Load(eSprite::TextWheel,  "textwheel"); 
  m_pRenderer->Load(eSprite::Ship, "ship");
  m_pRenderer->EndResourceUpload(); //End loading resources
} //LoadImages

/// Initialize the audio player and load game sounds.

void CGame::LoadSounds(){
  m_pAudio->Initialize(eSound::Size);
  m_pAudio->Load(eSound::Grunt, "grunt");
  m_pAudio->Load(eSound::Clang, "clang");
  m_pAudio->Load(eSound::Oink, "oink");
} //LoadSounds

/// Release all of the DirectX12 objects by deleting the renderer.

void CGame::Release(){
  delete m_pRenderer;
  m_pRenderer = nullptr; //for safety
} //Release

/// Call this function to start a new game. This should be re-entrant so that
/// you can restart a new game without having to shut down and restart the
/// program.

void CGame::BeginGame(){  
  delete m_pShipSpriteDesc;
  //Spawn Position applied to player on startup
  XMFLOAT2 spawnPos(m_vWinCenter.x, m_vWinCenter.y - 140.0f);
  m_pShipSpriteDesc = new LSpriteDesc2D((UINT)eSprite::Ship, spawnPos);
} //BeginGame

/// Poll the keyboard state and respond to the key presses that happened since
/// the last frame.

void CGame::KeyboardHandler(){
  m_pKeyboard->GetState(); //get current keyboard state 
  
  if(m_pKeyboard->TriggerDown(VK_F1)) //help
    ShellExecute(0, 0, "https://larc.unt.edu/code/physics/blank/", 0, 0, SW_SHOW);
  
  if(m_pKeyboard->TriggerDown(VK_F2)) //toggle frame rate 
    m_bDrawFrameRate = !m_bDrawFrameRate;
  
  if(m_pKeyboard->TriggerDown(VK_SPACE)) //play sound
    m_pAudio->play(eSound::Clang);

  if(m_pKeyboard->TriggerUp(VK_SPACE)) //play sound
    m_pAudio->play(eSound::Grunt);
  if (m_pKeyboard->TriggerDown('O'))
      m_pAudio->play(eSound::Oink);
  
  if(m_pKeyboard->TriggerDown(VK_BACK)) //restart game
    BeginGame(); //restart game
} //KeyboardHandler

/// Draw the current frame rate to a hard-coded position in the window.
/// The frame rate will be drawn in a hard-coded position using the font
/// specified in gamesettings.xml.

void CGame::DrawFrameRateText(){
  const std::string s = std::to_string(m_pTimer->GetFPS()) + " fps"; //frame rate
  const Vector2 pos(m_nWinWidth - 128.0f, 30.0f); //hard-coded position
  m_pRenderer->DrawScreenText(s.c_str(), pos); //draw to screen
} //DrawFrameRateText

/// Draw the game objects. The renderer is notified of the start and end of the
/// frame so that it can let Direct3D do its pipelining jiggery-pokery.

void CGame::RenderFrame(){
  m_pRenderer->BeginFrame(); //required before rendering
  m_pRenderer->Draw(eSprite::Background, m_vWinCenter); //draw background
  m_pRenderer->Draw(m_pShipSpriteDesc); //draw ship sprite
  if(m_bDrawFrameRate)DrawFrameRateText(); //draw frame rate, if required

  m_pRenderer->EndFrame(); //required after rendering
} //RenderFrame

/// This function will be called regularly to process and render a frame
/// of animation, which involves the following. Handle keyboard input.
/// Notify the  audio player at the start of each frame so that it can prevent
/// multiple copies of a sound from starting on the same frame.  
/// Move the game objects. Render a frame of animation.

void CGame::ProcessFrame(){
  KeyboardHandler(); //handle keyboard input
  m_pAudio->BeginFrame(); //notify audio player that frame has begun

  m_pTimer->Tick([&](){ //all time-dependent function calls should go here
   
    const int xWindow = m_nWinWidth;
    const int yWindow = m_nWinHeight;
    //Temporary solution for border issue
    const float offset = 120.0f;
    const float zeroPointX = 140.0f;
    const float zeroPointY = 140.0f;
    const float playerSpeed = 200.0f;

    const float playerLimitRight = xWindow - (m_pRenderer->GetWidth(eSprite::Ship)-offset);
    const float playerLimitY = yWindow/1.5 - (m_pRenderer->GetHeight(eSprite::Ship)-offset);
    //Using the reference(&) pointer before the variable allows for the variable to reference the same memory location as the dereferenced sprite position
    float &playerX = m_pShipSpriteDesc->m_vPos.x;
    float &playerY = m_pShipSpriteDesc->m_vPos.y;

    const float t = m_pTimer->GetFrameTime(); //frame interval in seconds

    /*Keyboard triggers for when game is active*/
    if (m_pKeyboard->Down(VK_RIGHT)) {
        if (playerX > playerLimitRight) {
            playerX = playerLimitRight;
        }
        playerX += t * playerSpeed;
    }

    if (m_pKeyboard->Down(VK_LEFT)) {
        if (playerX < zeroPointX) {
            playerX = zeroPointX;
        }
        playerX -= t * playerSpeed;
    }

    if (m_pKeyboard->Down(VK_UP)) {
        if (playerY > playerLimitY) {
            playerY = playerLimitY;
        }
        playerY += t * playerSpeed;
    }
        
    if (m_pKeyboard->Down(VK_DOWN)) {
        if (playerY < zeroPointY) {
            playerY = zeroPointY;
        }
        playerY -= t * playerSpeed;
    }
        
  });

  RenderFrame(); //render a frame of animation
} //ProcessFrame