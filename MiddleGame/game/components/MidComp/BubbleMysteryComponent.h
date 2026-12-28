#pragma once
#include "registrars.h"
#include "editor_file_utils.h"
#define MIDDLEBUBBLEMYSTERYCOMPONENT(X) 

namespace components {
	struct BubbleMysteryComponent {

	};

	template<typename V>
	void reflectBubbleMysteryComponent(middle::MiddleMan& shape, V& v) {
        auto comp = middle::getComponent<BubbleMysteryComponent>(shape);
        #define X(f) v(#f, comp->f);
            MIDDLEBUBBLEMYSTERYCOMPONENT(X)
        #undef X
	}
}
