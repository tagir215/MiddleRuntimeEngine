#pragma once
#include <vector>
#include "game_state.h"

namespace bubble{
	typedef std::vector<midMath::Vector2> BubbleLayout;
    inline std::vector<BubbleLayout> layouts =
    {
		// 1
		{{0.5f, 0.5f}},

		// 2 - horizontal
		{{0.25f, 0.5f},
		 {0.75f, 0.5f}},

		 // 3 - one top, two bottom
		 {{0.5f, 0.58f},
		  {0.2f, 0.42f},
		  {0.8f, 0.42f}},

		  // 4 - 2x2
		  {{0.2f, 0.58f},
		   {0.8f, 0.58f},
		   {0.2f, 0.42f},
		   {0.8f, 0.42f}},

		   // 5 - pentagon
		   {{0.5f, 0.62f},
			{0.85f, 0.55f},
			{0.72f, 0.38f},
			{0.28f, 0.38f},
			{0.15f, 0.55f}},

			// 6 - 3x2
			{{0.15f, 0.58f},
			 {0.5f, 0.58f},
			 {0.85f, 0.58f},
			 {0.15f, 0.42f},
			 {0.5f, 0.42f},
			 {0.85f, 0.42f}},

			 // 7 - 4 top, 3 bottom
			 {{0.1f, 0.58f},
			  {0.367f, 0.58f},
			  {0.633f, 0.58f},
			  {0.9f, 0.58f},
			  {0.2f, 0.42f},
			  {0.5f, 0.42f},
			  {0.8f, 0.42f}},

			  // 8 - 4x2
			  {{0.1f, 0.58f},
			   {0.367f, 0.58f},
			   {0.633f, 0.58f},
			   {0.9f, 0.58f},
			   {0.1f, 0.42f},
			   {0.367f, 0.42f},
			   {0.633f, 0.42f},
			   {0.9f, 0.42f}},

			   // 9 - 5 top, 4 bottom
			   {{0.08f, 0.58f},
				{0.29f, 0.58f},
				{0.5f, 0.58f},
				{0.71f, 0.58f},
				{0.92f, 0.58f},
				{0.185f, 0.42f},
				{0.395f, 0.42f},
				{0.605f, 0.42f},
				{0.815f, 0.42f}}, };

	inline BubbleLayout powerLayout =
	{
		{0.333f, 0.333f},
		{0.666f, 0.666f}
	};

	inline BubbleLayout summationLayout =
	{
		{0.25f, 0.333f},
		{0.25f, 0.666f},
		{0.75f, 0.5f},
	};

	inline BubbleLayout swapLayout = {
		{0.5,0.5f}
	};

	inline const float scaleRatio = 0.63f;
	inline const float oneChildScaleRatio = 0.500f;

	inline const float powerBaseRatio = 0.3f;
	inline const float powerExponentRatio = 0.3f;

	inline const float summationIndexRatio = 0.25f;
	inline const float summationUpperLimitRatio = 0.25f;
	inline const float summationSummandRatio = 0.35f;

	inline const float swapChildRatio = 1.0f;

	void updateScale(middle::GameState* gameState, middle::Id id, float scalar, float smoothFactor);
	void updateSummationLayoutScale(middle::GameState* gameState, middle::Id id, float smoothFactor);
	void updatePowerLayoutScale(middle::GameState* gameState, middle::Id id, float smoothFactor);
	void updateBubbleLayoutScale(middle::GameState* gameState, middle::Id id, float smoothFactor);
	void updateSwapButtonLayoutScale(middle::GameState* gameState, middle::Id id, float smoothFactor);
	void updateSummationLayout(middle::GameState* gameState, middle::Id id, float width, float moveRatio);
	void updatePowerLayout(middle::GameState* gameState, middle::Id id, float width, float moveRatio);
	void updateBubbleLayout(middle::GameState* gameState, middle::Id id, float width, float moveRatio);
	void updateSwapButtonLayout(middle::GameState* gameState, middle::Id id, float width);
}
