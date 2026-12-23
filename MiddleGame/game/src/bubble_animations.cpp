#include "bubble_animations.h"
#include "middle_shape_utils.h"
#include "MidComp/PauseLayoutTag.h"
#include "MidComp/Rectangle.h"
#include "animation_actions.h"
#include "bubble_utils.h"

namespace bubbleAnimations {


	void MoveAndWaitAnimation::start(middle::GameState* gameState)
	{
	}

	void MoveAndWaitAnimation::update(middle::GameState* gameState)
	{
		middle::setLocalPosition(gameState, idToMove, targetTransform.position);
		middle::setLocalScale(gameState, idToMove, targetTransform.scale);
	}


	void NewContainerAnimation::start(middle::GameState* gameState)
	{
		duration = 1.0f;
		gameState->animations.push_back(shared_from_this());
	}

	void NewContainerAnimation::update(middle::GameState* gameState)
	{
		const float prevT = prevProgress / duration;
		const float t = progress / duration;

		const float sinkDuration = 0.37f;
		const float quarterMilestone = 0.25f;
		const float emergeDuration = 0.37f;

		const float sinkDepth = bubble::bubbleAxis;
			
		//prevFrame = animationKeyFrames.back();
		// frame 1
		if (prevT == 0) {
			auto& inputs = action->inputs;
			middle::Id idA = inputs[bubbleActions::ExecuteAddition::ID_TO_ADD];
			middle::Id idB = inputs[bubbleActions::ExecuteAddition::ID_TO_ADD_INTO];
			// A, B and Result
			actorIds.resize(3);
			actorIds[ELEMENT_A] = idA;
			actorIds[ELEMENT_B] = idB;
			middle::Id parentId = middle::getParent(gameState, idA);
			addChildAnimation<SinkAnimation>(gameState, this,
				idA,
				parentId,
				sinkDepth,
				duration* sinkDuration,
				middle::getLocalPosition(gameState, idA),
				middle::getLocalScale(gameState, idA)
			);
			addChildAnimation<SinkAnimation>(gameState, this,
				idB,
				parentId,
				sinkDepth,
				duration * sinkDuration,
				middle::getLocalPosition(gameState, idB),
				middle::getLocalScale(gameState, idB)
			);
		}

		if (isHittingMilestone(t, prevT, quarterMilestone)) {
			middle::Id parentId = middle::getParent(gameState, actorIds[ELEMENT_A]);
			std::vector<middle::Id>children;
			middle::getChildren(gameState, parentId, children);
			for (middle::Id id : children) {
				if (id == actorIds[ELEMENT_A] || id == actorIds[ELEMENT_B]) {
					continue;
				}
				siblingIds.push_back(id);
			}
			addChildAnimation<SinkEmergeSiblings>(gameState, this,
				parentId,
				siblingIds,
				siblingTransforms,
				sinkDepth,
				0.75f
			);
		}

		if (isHittingMilestone(t, prevT, sinkDuration)) {
			action->execute(gameState);

			middle::Id containerId = action->outputs[bubbleActions::ExecuteAddition::ID_RESULT_ADDITION];
			actorIds[NEW_CONTAINER] = containerId;
			middle::Id parentId = middle::getParent(gameState, containerId);

			bubble::recursiveBubbleLayoutUpdate(gameState, parentId);
			bubble::recursiveBubbleLayoutScaleUpdate(gameState, parentId);

			midMath::Vector3 localStartPos = middle::getLocalPosition(gameState, containerId);
			localStartPos.y += sinkDepth;

			addChildAnimation<EmergeAnimation>(gameState, this,
				containerId,
				parentId,
				sinkDepth,
				duration * emergeDuration,
				localStartPos,
				middle::getLocalScale(gameState, containerId)
			);
		}

		playChildAnimations(gameState);
	}

	void SinkAnimation::start(middle::GameState* gameState) {
	}


	void SinkAnimation::update(middle::GameState* gameState)
	{
		midMath::Vector3 refGlobalScale = middle::getGlobalScale(gameState, refId);
		float scaledSinkDepth = sinkDepth * refGlobalScale.x;

		float t = progress / duration;

		const midMath::Vector3 targetYOffset = { 0, scaledSinkDepth * t,0 };

		midMath::Vector3 refPos = middle::getGlobalPosition(gameState, refId);
		midMath::Vector3 currLocalPos = midMath::Vector3Multiply(initLocalPosition, refGlobalScale);
		midMath::Vector3 currentTargetGlobalPos = refPos + currLocalPos + targetYOffset;
		middle::setGlobalPosition(gameState, idToSink, currentTargetGlobalPos);

		midMath::Vector3 targetGlobalScale = midMath::Vector3Multiply(initLocalScale, refGlobalScale);
		middle::setGlobalScale(gameState, idToSink, targetGlobalScale);
	}

	void EmergeAnimation::start(middle::GameState* gameState) {
	}

	void EmergeAnimation::update(middle::GameState* gameState)
	{
		midMath::Vector3 globalScale = middle::getGlobalScale(gameState, refId);
		float scaledEmergeHeight = emergeHeight * globalScale.x;

		float t = progress / duration;

		const midMath::Vector3 targetYOffset = { 0, -scaledEmergeHeight * t,0 };

		midMath::Vector3 refPos = middle::getGlobalPosition(gameState, refId);
		midMath::Vector3 currLocalPos = midMath::Vector3Multiply(initLocalPosition, globalScale);
		midMath::Vector3 currentTargetGlobalPos = refPos + currLocalPos + targetYOffset;
		middle::setGlobalPosition(gameState, idToSink, currentTargetGlobalPos);

		//???
		midMath::Vector3 targetGlobalScale = midMath::Vector3Multiply(initLocalScale, globalScale);
		middle::setGlobalScale(gameState, idToSink, targetGlobalScale);
	}


	void SinkEmergeSiblings::update(middle::GameState* gameState)
	{

		float t = progress / duration;
		float prevT = prevProgress / duration;
		const float halfMilestone = 0.5f;

		if (prevT == 0) {
			for (int i = 0; i < siblingIds.size(); ++i) {
				auto id = siblingIds[i];
				addChildAnimation<SinkAnimation>(gameState, this,
					id,
					parentId,
					sinkDepth,
					duration * halfMilestone,
					middle::getLocalPosition(gameState, id),
					middle::getLocalScale(gameState, id)
				);
			}
		}

		if (isHittingMilestone(t, prevT, halfMilestone)) {
			for (middle::Id id : siblingIds) {
				auto currLocalPos = middle::getLocalPosition(gameState, id);
				currLocalPos.y += sinkDepth;

				addChildAnimation<EmergeAnimation>(gameState, this,
					id,
					parentId,
					sinkDepth,
					duration * halfMilestone,
					currLocalPos,
					middle::getLocalScale(gameState, id)
				);
			}
		}

		playChildAnimations(gameState);
	}

	void SinkEmergeSiblings::start(middle::GameState* gameState)
	{

	}

}
