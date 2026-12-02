/**
 * @file	 EntityManager.cpp
 * @author	 Yu Xuan (Saahil for sprites and animations)
 * @brief	 Used to manage Entities and their spawning/drawing/getting, etc
 */


#include "../pch.h"
#include "EntityManager.hpp"

namespace EntityManager {
	std::unordered_map<std::string, std::unique_ptr<Entity::Entity>> entities;

	// dumping this here for now so i can test it
	SpriteManager::SpriteSheet* playerAttackSpritesheet = nullptr;
	SpriteManager::SpriteSheet* movementSpritesheet = nullptr;

	// Resources EntityManager owns for the current room.
	// Loaded/created in init() or on demand, released in clear().
	AEGfxTexture* bossSprite = nullptr;					// shared by every boss
	AEGfxTexture* enemySprite = nullptr;				// shared by every normal enemy
	Inventory::Weapon* playerWeapon = nullptr;			// see givePlayerWeapon()
	Inventory::Weapon* enemyWeapon = nullptr;			// see spawnEnemies()

	
	Entity::Entity* get(const std::string& name) {
		auto it = entities.find(name);
		return (it != entities.end()) ? it->second.get() : nullptr;
	}

	Entity::Player* getPlayer(const std::string& name) {
		return dynamic_cast<Entity::Player*>(get(name));
	}

	Entity::NPC* getNPC(const std::string& name) {
		return dynamic_cast<Entity::NPC*>(get(name));
	}

	Entity::Enemy* getEnemy(const std::string& name) {
		return dynamic_cast<Entity::Enemy*>(get(name));
	}

	// Entities dont have an update function yet
	//void updateAll() {
	//	for (auto& pair : entities) {
	//		pair.second->update();
	//	}
	//}

	void drawAll() {
		for (auto& pair : entities) {
			pair.second->draw();
		}
	}

	void draw(const std::string& name) {
		auto it = entities.find(name);
		if (it != entities.end()) {
			it->second->draw();
		}
	}

	void init(void) {
		// Already initialized for this room (e.g. init() called twice, or the previous screen
		// never called clear()). Loading again would leak every texture below.
		if (get("player") != nullptr) return;

		// initialize the sprite sheet to attack
		playerAttackSpritesheet = SpriteManager::loadSpriteSheet("playerAttackSpritesheet", "Assets/Images/Items/-sword.png", 297.0f, 117.0f, 99.0f, 117.0f);
		/*movementSpritesheet = SpriteManager::loadSpriteSheet("playerSpritesheet", "Assets/Images/SpriteSheets/player_spritesheet.png", 160.0f, 160.0f, 40.0f, 40.0f);*/

		// Initialize player
		EntityManager::create<Entity::Player>("player", 0.0f, 0.0f, 50.0f, 50.0f, 100.0f, 5.0f, 5.0f);

		auto* player = EntityManager::getPlayer("player");

		// Enemy textures: loaded once here and shared, instead of once per enemy
		bossSprite = AEGfxTextureLoad("Assets/Images/Entities/Enemies/ghost.png");
		enemySprite = AEGfxTextureLoad("Assets/Images/Entities/Enemies/crab.png");

		player->setSpritesheet("playerSpritesheet", "Assets/Images/SpriteSheets/player_spritesheet.png",
			160.0f, 160.0f,
			40.0f, 40.0f
		);
		
		player->setAttackAnimation("playerAttack", "playerAttackSpritesheet", 0, 0, 3, 0.4f, true);


		// Initialize NPCs (each NPC owns its texture; clear() unloads it)
		auto* soroor = EntityManager::create<Entity::NPC>("soroor", -500.0f, 50.0f, 50.0f, 50.0f, 100.0f, 0.0f, 5.0f);
		auto* gerald = EntityManager::create<Entity::NPC>("gerald", -50.0f, 200.0f, 50.0f, 50.0f, 100.0f, 0.0f, 5.0f);

		
		
		/*EntityManager::create<Entity::NPC>("SORAWR", -500.0f, 50.0f, 50.0f, 50.0f, 100.0f, 0.0f, 5.0f);*/
		//UNREFERENCED_PARAMETER(smelly);


		// Set NPC sprites
		gerald->setSprite(AEGfxTextureLoad("Assets/Images/Entities/Gerald_Stationary.png"));
		soroor->setSprite(AEGfxTextureLoad("Assets/Images/Entities/Soroor_Stationary.png"));

	}



	// enemies stored separately so we can clear per-room
	std::vector<std::unique_ptr<Entity::Enemy>> enemies;

	void spawnEnemies(int count, float areaW, float areaH, float difficultyMult) {
		enemies.clear();

		// One weapon shared by this room's enemies. Free the previous room's first.
		delete enemyWeapon;
		enemyWeapon = dynamic_cast<Inventory::Weapon*>(Inventory::ItemRegistry::createItem(Inventory::ItemID::WOODEN_SWORD));

		bool isBoss = difficultyMult >= 3.0f;
		float armor = isBoss ? 5.0f : 0.0f;
		if (isBoss && enemyWeapon) enemyWeapon->setDamage(30.0f);

		for (int i = 0; i < count; i++) {

			// random position within room bounds, with some padding
			float x = AERandFloat() * areaW - (areaW * 0.5f);
			float y = AERandFloat() * areaH - (areaH * 0.5f);

			// Build the enemy directly in its unique_ptr (no temporary copy)
			auto enemy = std::make_unique<Entity::Enemy>(
				x, y, 50.0f * difficultyMult, 50.0f * difficultyMult, 50.0f * difficultyMult, 2.0f, armor);

			// Shared texture owned by EntityManager, so enemies must never unload it themselves
			enemy->setSprite(isBoss ? bossSprite : enemySprite);

			enemies.push_back(std::move(enemy));
		}

		weaponEnemies(enemyWeapon);
	}

	Inventory::Weapon* givePlayerWeapon(Entity::Player* player, int itemID) {
		if (player == nullptr) return nullptr;

		// Replace (and free) whatever weapon we handed out before
		delete playerWeapon;
		playerWeapon = dynamic_cast<Inventory::Weapon*>(Inventory::ItemRegistry::createItem(itemID));

		player->setWeapon(playerWeapon);
		if (playerWeapon) player->setAtkSpd(playerWeapon->getAttackSpeed());
		return playerWeapon;
	}

	void clearEnemies() {
		enemies.clear();
	}

	void updateEnemies(Entity::Player& player) {
		for (auto& e : enemies) {
			e->checkDeath(player);
			if (e->isAlive()) {
				e->tickAttackTimer();
				if (e->canAttack()) {
					e->attack(player);
					e->resetAttackTimer();
				}
			}
		}
	}

	void weaponEnemies(Inventory::Weapon* weapon) { 
		for (auto& e : enemies) { 
			e->setWeapon(weapon);
		} 
	}

	void attackEnemies(Entity::Player& player) {
		for (auto& e : enemies) {
			if (e->isAlive()) {
				player.attack(*e);
				if (e->getHp() <= 0) e->setHp(0);
			}
		}
	}

	void drawEnemies(Entity::Player& player, World::worldGrid& Griddy, bool pause) {
		for (auto& e : enemies) {
			e->draw(player, Griddy, pause);
		}
	}

	bool allEnemiesDead() {
		for (auto& e : enemies)
			if (e->isAlive()) return false;
		return true;
	}

	static void unloadTexture(AEGfxTexture*& tex) {
		if (tex != nullptr) {
			AEGfxTextureUnload(tex);
			tex = nullptr;
		}
	}

	// Releases everything init(), spawnEnemies() and givePlayerWeapon() created.
	void clear() {
		// Enemies only borrow the shared textures and weapon, so just drop them.
		// (Previously they were left in the vector, so a room that didn't spawn
		// enemies still "had" the last room's enemies.)
		enemies.clear();

		// Player and NPCs own their sprite textures (NPCs load theirs in init())
		for (auto& pair : entities) {
			pair.second->clean();
		}
		entities.clear();

		// Entities are gone, so nothing points at these any more
		unloadTexture(bossSprite);
		unloadTexture(enemySprite);
		delete playerWeapon;
		playerWeapon = nullptr;
		delete enemyWeapon;
		enemyWeapon = nullptr;

		// Also unloads "playerAttackSpritesheet" and the player's spritesheet
		SpriteManager::clear();
	}
}


