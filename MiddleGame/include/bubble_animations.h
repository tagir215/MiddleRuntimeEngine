#pragma once
#include "game_state.h"
#include "bubble_actions.h"

namespace bubbleAnimations {

	struct AnimationTransform {
		midMath::Vector3 position = { 0,0,0 };
		midMath::Vector3 scale = { 1,1,1 };
		midMath::Quaternion rotation{ 0,0,0,0 };
	};

	typedef std::vector<AnimationTransform> AnimationTransforms;

	using ActionPtr = std::shared_ptr<bubbleActions::BubbleAction>;
	

	struct BubbleAnimation : public middle::Animation {
		ActionPtr action;
		AnimationTransforms prevFrame;
		AnimationTransforms siblingTransforms;
		std::vector<middle::Id> actorIds;
		std::vector<middle::Id> siblingIds;
	};


	using AnimationPtr = std::shared_ptr<BubbleAnimation>;


	class BubbleAnimationWrapper : public bubbleActions::BubbleAction {
	public:

		AnimationPtr animation;
		BubbleAnimationWrapper(AnimationPtr animationPtr) {
			this->animation = animationPtr;
		}

		void execute(middle::GameState* gameState) override {
			animation->start(gameState);
		}
		void undo(middle::GameState* gameState) override {
			animation->action->undo(gameState);
		}
	};

	class AdditionAnimation : public BubbleAnimation {
	public:
		enum Roles {
			ELEMENT_A,
			ELEMENT_B,
			NEW_CONTAINER
		};

		void start(middle::GameState* gameState) override;

		AdditionAnimation(ActionPtr action) {
			this->action = action;
		}

		void update(middle::GameState* gameState) override;
	};

	class MultiplicationAnimation : public BubbleAnimation {
	public:
		enum Roles {
			ELEMENT_A,
			ELEMENT_B,
			NEW_CONTAINER
		};
		int inputBChildIterationIndex = 0;
		std::vector<middle::Id>inputBChildren;

		void start(middle::GameState* gameState) override;

		MultiplicationAnimation(ActionPtr action) {
			this->action = action;
		}

		void update(middle::GameState* gameState) override;
	};


	//class PopAnimation : public BubbleAnimation {
	//public:
	//	enum Roles {
	//		TO_POP,
	//	};
	//	int inputBChildIterationIndex = 0;
	//	std::vector<middle::Id>inputBChildren;

	//	void update(middle::GameState* gameState) override;

	//	PopAnimation(ActionPtr action) {
	//		this->action = action;
	//	}

	//	void update(middle::GameState* gameState) override;
	//};



	class MoveAndWaitAnimation : public middle::Animation {
	public:
		middle::Id idToMove;
		AnimationTransform targetTransform;

		MoveAndWaitAnimation(middle::Id idToMove, const AnimationTransform& targetTransform, float duration) {
			this->idToMove = idToMove;
			this->duration = duration;
			this->targetTransform = targetTransform;
		}

		void update(middle::GameState* gameState) override;
		void start(middle::GameState* gameState) override;
		void setDuration(float duration) {
			this->duration = duration;
		}
	};


	class SinkAnimation : public middle::Animation {
	public:
		middle::Id idToSink;
		middle::Id refId;
		midMath::Vector3 initLocalPosition = {};
		midMath::Vector3 initLocalScale = {};
		float sinkDepth = 0;

		SinkAnimation(middle::Id idToSink, middle::Id sinkDepthRefId, float sinkDepth, float duration, const midMath::Vector3& initLocalPos, const midMath::Vector3& initLocalScale) {
			this->idToSink = idToSink;
			this->refId = sinkDepthRefId;
			this->duration = duration;
			this->initLocalPosition = initLocalPos;
			this->initLocalScale = initLocalScale;
			this->sinkDepth = sinkDepth;
		}

		void update(middle::GameState* gameState) override;
		void start(middle::GameState* gameState) override;
		void setDuration(float duration);
	};

	class SinkWaitAnimation : public middle::Animation {
	public:
		middle::Id idToSink;
		middle::Id refId;
		midMath::Vector3 initLocalPosition = {};
		midMath::Vector3 initLocalScale = {};
		float sinkDepth = 0;
		float sinkDuration = 0;

		SinkWaitAnimation(middle::Id idToSink, middle::Id sinkDepthRefId, float sinkDepth, float duration, float sinkDuration, const midMath::Vector3& initLocalPos, const midMath::Vector3& initLocalScale) {
			this->idToSink = idToSink;
			this->refId = sinkDepthRefId;
			this->duration = duration;
			this->sinkDuration = sinkDuration;
			this->initLocalPosition = initLocalPos;
			this->initLocalScale = initLocalScale;
			this->sinkDepth = sinkDepth;
		}

		void update(middle::GameState* gameState) override;
		void start(middle::GameState* gameState) override;
		void setDuration(float duration) {
			this->duration = duration;
		}
	};

	class WaitEmergeAnimation : public middle::Animation {
	public:
		middle::Id idToEmerge;
		middle::Id refId;
		midMath::Vector3 initLocalPosition = {};
		midMath::Vector3 initLocalScale = {};
		float emergeHeight = 0;
		float waitDuration = 0;

		WaitEmergeAnimation(middle::Id idToEmerge, middle::Id sinkDepthRefId, float emergeHeight, float duration, float waitDuration, const midMath::Vector3& initLocalPos, const midMath::Vector3& initLocalScale) {
			this->idToEmerge = idToEmerge;
			this->refId = sinkDepthRefId;
			this->duration = duration;
			this->waitDuration = waitDuration;
			this->initLocalPosition = initLocalPos;
			this->initLocalScale = initLocalScale;
			this->emergeHeight = emergeHeight;
		}

		void update(middle::GameState* gameState) override;
		void start(middle::GameState* gameState) override;
		void setDuration(float duration) {
			this->duration = duration;
		}
	};


	inline bool isHittingMilestone(float t, float prevT, float milestone) {
		return prevT < milestone && t >= milestone;
	}

	class EmergeAnimation : public middle::Animation {
	public:
		middle::Id idToSink;
		middle::Id refId;
		midMath::Vector3 initLocalPosition = {};
		midMath::Vector3 initLocalScale = {};
		float emergeHeight = 0;

		EmergeAnimation(middle::Id idToSink, middle::Id sinkDepthRefId, float emergeHeight, float duration, const midMath::Vector3& initLocalPos, const midMath::Vector3& initLocalScale) {
			this->idToSink = idToSink;
			this->refId = sinkDepthRefId;
			this->duration = duration;
			this->initLocalPosition = initLocalPos;
			this->initLocalScale = initLocalScale;
			this->emergeHeight = emergeHeight;
		}

		void update(middle::GameState* gameState) override;
		void start(middle::GameState* gameState) override;
		void setDuration(float duration);
	};


	// sink and emerge siblings that are not part of the animation
	class SinkEmergeSiblings : public middle::Animation {
	public:
		std::vector<AnimationTransform> initTransforms;
		std::vector<middle::Id> siblingIds;
		middle::Id parentId;
		float sinkDepth = 0;

		SinkEmergeSiblings(middle::Id parentId, 
			const std::vector<middle::Id>& siblingIds, 
			const std::vector<AnimationTransform>& initTransforms, 
			float sinkDepth, float duration) {
			this->parentId = parentId;
			this->sinkDepth = sinkDepth;
			this->siblingIds = siblingIds;
			this->initTransforms = initTransforms;
			this->duration = duration;
		}

		void update(middle::GameState* gameState) override;
		void start(middle::GameState* gameState) override;
		void setDuration(float duration) {
			this->duration = duration;
		}
	};
}
