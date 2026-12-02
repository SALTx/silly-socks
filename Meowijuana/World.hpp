#ifndef WORLD_HPP
#define WORLD_HPP

/*
 * @file World.hpp
 * @author Andrea
 * @brief World stuff: Grid, Interacting with objects, Tracking completion, Drawing of objects and tiles, etc.
 */

#include "Graphics.hpp"
#include "Inventory.hpp"
#include "Managers/SpriteManager.hpp"


namespace Entity {
	class Player;
	class Entity;

}

namespace UI_Elements {
	class PlayerInventory;
}

namespace World
{
	extern bool dungeonTracker[3];
	extern int checkNum;
	extern bool restartLevels[5];

	enum behaviourFlag
	{
		// -- Misc. -- //
		Ground, // normal ground
		Wall, // walls, obstacle objects
		InteractableObj, // chest etc.

		// -- Crops -- //
		// Might need Change Grown Crops to the diff crops instead
		EmptyCropTile,
		PlantedCarrotCropTile,
		PlantedCherryCropTile,
		PlantedPotatoCropTile,

		CarrotCropTile,
		CherryCropTile,
		PotatoCropTile,

		// -- Teleporter stuff -- //
		OOB,
		Teleporter1,
		TeleporterBlue,

		Teleporter2,
		TeleporterGreen,

		Teleporter3,
		TeleporterRed,
	};

	struct tileObject
	{
		int objID = 0;
		std::string name;
		std::string description;
		AEGfxTexture* image = nullptr;

		SpriteManager::Sprite sprite;
		bool useSprite = false;
	};

	class worldGrid
	{
	private:
		std::vector<std::vector<int>> tilesID;
		std::unordered_map<int, tileObject> tileDatabase;
		int gridWidth, gridHeight, tileSize;
		int row, column;
		float offsetX, offsetY;
		bool drawWall = false;

	public:
		
		worldGrid();
		~worldGrid();

		worldGrid(const worldGrid&) = delete;
		worldGrid& operator=(const worldGrid&) = delete;

		// Initialize the grid with given dimensions
		void initGrid(int width, int height, int size);
		void initMapTexture();
		void outWorldMap(const std::string& filename);
		
		std::pair<int, int> getIndex(float cordX, float cordY) const;

		int& pointerToTile(int gridX, int gridY);
		const int getTileID(int gridX, int gridY) const;

		void fillGrid(const std::string& filename);

		// Get grid dimensions
		int getWidth() const { return gridWidth; }
		int getHeight() const { return gridHeight; }
		int getTileSize() const { return tileSize; }
		int getRow() const { return row; }
		int getColumn() const { return column; }
		float getOffsetX() const { return offsetX; }
		float getOffsetY() const { return offsetY; }
		
		// Interactions with grid
		void toggleWall() { drawWall = !drawWall; }
		void drawTexture(const World::worldGrid& Griddy);
		void initTextureBox();
		void initMapTextureSprite(const std::string& filename);
		void unloadMapTexture();
		void replacingID(int oldID, int newID);
		void growPlants(World::worldGrid& Griddy);
		bool findTile(World::worldGrid& Griddy, int findID);
		size_t getTileDatabaseSize() const { return tileDatabase.size(); }
	};

	// --- Tiler Helper functions --- //
	// Active Tile -> based on the user position and the mouse as well (ref stardew valley)
	std::pair<int, int> activeTile(float userX, float userY, const World::worldGrid& Griddy);

	// Get World Coords -> Translate Array index to real word coordinates
	std::pair<float, float> getWorldCoords(std::pair<int, int> tile, const World::worldGrid& Griddy);

	// --- Tile Interaction stuff --- //
	void interactTile(std::pair<int, int> tile, World::worldGrid& Griddy, UI_Elements::PlayerInventory inven, Entity::Player& user);

	bool useItemOnTile(std::pair<int, int> activeTile, World::worldGrid& grid, UI_Elements::PlayerInventory inven, Entity::Player& user);

	// --- These two can moved to Inventory --- //
	void useInventoryItem(World::worldGrid& Griddy, UI_Elements::PlayerInventory inven, Entity::Player& user);
	
	void checkCarrotSwordConsume(UI_Elements::PlayerInventory& inven, Entity::Player& user);
	// --- These two can moved to Inventory --- //

	void drawIndicatorsOnTileType(const World::worldGrid& Griddy, int ID, Animations::Indicator& ind);

	// Based on user position -> check what tile user is on then change interactions respectively
	void standOnTile(int& next, Entity::Player& user, World::worldGrid& Griddy, int nextlvl, int teleporterID);

	// --- Tile Draw Stuff --- //
	void drawTile(std::pair<int, int> tile, const World::worldGrid& Griddy);

	void ResetAllGameState();

	void drawGrid();
	void freeGrid();

}


#endif // WORLD_HPP