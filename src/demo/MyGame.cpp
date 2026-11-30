#include "MyGame.h"

MyGame::MyGame() : AbstractGame(), score(0), lives(3), numKeys(5), gameWon(false), box(5, 5, 30, 30) {
	TTF_Font * font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
	gfx->useFont(font);
	gfx->setVerticalSync(true);

    for (int i = 0; i < numKeys; i++) {
        std::shared_ptr<GameKey> k = std::make_shared<GameKey>();
        k->isAlive = true;
        k->pos = Point2(getRandom(0, 750), getRandom(0, 550));
        gameKeys.push_back(k);
    }

	playerMovement = &input->getKeyBindingCategories("PlayerMovement");

	input->updateKeyBinding("PlayerMovement", "MoveLeft", "4+13", 0);

	printf((*playerMovement)["MoveLeft"].GetReadableBinding(0).c_str());
	printf("\n");

	input->SaveChangesToFile();
}

MyGame::~MyGame() {
	
}

void MyGame::handleKeyEvents() 
{
	int speed = 3;

	if ((*playerMovement)["MoveUp"].isHeld()) 
	{
		velocity.y = -speed;
	}

	if ((*playerMovement)["MoveDown"].isHeld()) {
		velocity.y = speed;
	}

	if ((*playerMovement)["MoveLeft"].isHeld()) {
		velocity.x = -speed;
	}

	if ((*playerMovement)["MoveRight"].isHeld()) 
	{
		velocity.x = speed;
	}
}

// void MyGame::handleKeyEvents() {
// 	int speed = 3;

// 	if (eventSystem->isPressed(Key::W)) {
// 		velocity.y = -speed;
// 	}

// 	if (eventSystem->isPressed(Key::S)) {
// 		velocity.y = speed;
// 	}

// 	if (eventSystem->isPressed(Key::A)) {
// 		velocity.x = -speed;
// 	}

// 	if (eventSystem->isPressed(Key::D)) {
// 		velocity.x = speed;
// 	}
// }

void MyGame::update() {
	box.x += velocity.x;
	box.y += velocity.y;

	for (auto key : gameKeys) {
		if (key->isAlive && box.contains(key->pos)) {
			score += 200;
			key->isAlive = false;
			numKeys--;
		}
	}

	velocity.x = 0;
    velocity.y = 0;

	if (numKeys == 0) {
		gameWon = true;
	}
}

void MyGame::render() {
	gfx->setDrawColor(SDL_COLOR_RED);
	gfx->drawRect(box);

	gfx->setDrawColor(SDL_COLOR_YELLOW);
	for (auto key : gameKeys)
        if (key->isAlive)
		    gfx->drawCircle(key->pos, 5);
}

void MyGame::renderUI() {
	gfx->setDrawColor(SDL_COLOR_AQUA);
	std::string scoreStr = std::to_string(score);
	gfx->drawText(scoreStr, 780 - scoreStr.length() * 50, 25);

	if (gameWon)
		gfx->drawText("YOU WON", 250, 500);
}