#pragma once
#include "registrars.h"
#include "editor_file_utils.h"
#define /*COMPONENTNAME*/(X) 
	X(todo)

namespace components {
	struct /*componentName*/ {

	};

	template<typename V>
	void reflect/*componentName*/(middle::MiddleMan& shape, V& v) {
        auto comp = middle::getComponent</*componentName*/>(shape);
        #define X(f) v(#f, comp->f);
            /*COMPONENTNAME*/(X)
        #undef X
	}

}
