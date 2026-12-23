#include "bubble_animations.h"
#include "middle_shape_utils.h"
#include "MidComp/PauseLayoutTag.h"
#include "MidComp/Rectangle.h"
#include "animation_actions.h"
#include "bubble_utils.h"

namespace bubbleAnimations {


	AnimationTransforms AdditionAnimation::captureBefore(middle::GameState* gameState)
	{
		// set main actors
		AnimationTransforms state;
		state.resize(3);
		using e = bubbleActions::ExecuteAddition;
		middle::Id idA = action->inputs[e::ID_TO_ADD];
		middle::Id idB = action->inputs[e::ID_TO_ADD_INTO];
		state[ELEMENT_A].position = middle::getLocalPosition(gameState, idA);
		state[ELEMENT_B].position = middle::getLocalPosition(gameState, idB);
		state[ELEMENT_A].scale = middle::getLocalScale(gameState, idA);
		state[ELEMENT_B].scale = middle::getLocalScale(gameState, idB);

		// set siblings (not part of main transformation)
		middle::Id parentId = middle::getParent(gameState, idA);
		std::vector<middle::Id>children;
		middle::getChildren(gameState, parentId, children);
		for (middle::Id siblingId : children) {
			if (siblingId == idA || siblingId == idB) {
				continue;
			}
			AnimationTransform transform;
			transform.position = middle::getLocalPosition(gameState, siblingId);
			transform.scale = middle::getLocalScale(gameState, siblingId);
			siblingTransforms.push_back(transform);
			siblingIds.push_back(siblingId);
		}
		return state;
	}

	void AdditionAnimation::assignActors(middle::GameState* gameState)
	{
		actorIds.resize(3);
		middle::Id container = action->outputs.back();
		std::vector<middle::Id>children;
		middle::getChildren(gameState, container, children);
		using e = bubbleActions::ExecuteAddition;
		actorIds[ELEMENT_A] = children[0];
		actorIds[ELEMENT_B] = children[1];
		actorIds[NEW_CONTAINER] = container;
	}

	void MoveAndWaitAnimation::start(middle::GameState* gameState)
	{
	}

	void MoveAndWaitAnimation::update(middle::GameState* gameState)
	{
		middle::setLocalPosition(gameState, idToMove, targetTransform.position);
		middle::setLocalScale(gameState, idToMove, targetTransform.scale);
	}


	void AdditionAnimation::start(middle::GameState* gameState)
	{
		duration = 1.0f;
		middle::Id outputParent = middle::getParent(gameState, action->outputs.back());
		gameState->animations.push_back(shared_from_this());
	}

	void AdditionAnimation::update(middle::GameState* gameState)
	{
		const float prevT = prevProgress / duration;
		const float t = progress / duration;

		auto& prevKeyFrame = animationKeyFrames.back();

		const float sinkDuration = 0.37f;
		const float quarterMilestone = 0.25f;
		const float emergeDuration = 0.37f;

		const float sinkDepth = bubble::bubbleAxis;
			
		//prevFrame = animationKeyFrames.back();
		// frame 1
		if (prevT == 0) {
			middle::Id elementA = actorIds[ELEMENT_A];
			middle::Id elementB = actorIds[ELEMENT_B];
			middle::Id container = actorIds[NEW_CONTAINER];
			middle::Id referenceId = middle::getParent(gameState, container);

			// move container out of the way
			AnimationTransform containerTargetTransform;
			containerTargetTransform.position = middle::getLocalPosition(gameState, container);
			containerTargetTransform.scale = middle::getLocalScale(gameState, container);
			containerTargetTransform.position.y += sinkDepth;
			addChildAnimation<MoveAndWaitAnimation>(gameState, this,
				container,
				containerTargetTransform,
				duration * sinkDuration
				);

			for (int i = 0; i < siblingIds.size(); ++i) {
				middle::Id siblingId = siblingIds[i];
				addChildAnimation<MoveAndWaitAnimation>(gameState, this,
					siblingId,
					siblingTransforms[i],
					duration * quarterMilestone
				);
			}

			middle::Id parentId = middle::getParent(gameState, container);
			addChildAnimation<SinkAnimation>(gameState, this,
				elementA,
				parentId,
				sinkDepth,
				duration* sinkDuration,
				prevKeyFrame[ELEMENT_A].position,
				prevKeyFrame[ELEMENT_A].scale
			);
			addChildAnimation<SinkAnimation>(gameState, this,
				elementB,
				parentId,
				sinkDepth,
				duration* sinkDuration,
				prevKeyFrame[ELEMENT_B].position,
				prevKeyFrame[ELEMENT_B].scale
			);
		}

		if (isHittingMilestone(t, prevT, quarterMilestone)) {

			middle::Id container = actorIds[NEW_CONTAINER];
			auto ignoreIds = { container };
			middle::Id referenceId = middle::getParent(gameState, container);
			addChildAnimation<SinkEmergeSiblings>(gameState, this,
				referenceId,
				siblingIds,
				siblingTransforms,
				sinkDepth,
				0.75f
			);
		}



		if (isHittingMilestone(t, prevT, sinkDuration)) {
			middle::Id containerId = actorIds[NEW_CONTAINER];
			middle::Id parentId = middle::getParent(gameState, containerId);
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
				auto& id = siblingIds[i];
				addChildAnimation<SinkAnimation>(gameState, this,
					id,
					parentId,
					sinkDepth,
					duration * halfMilestone,
					initTransforms[i].position,
					initTransforms[i].scale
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
