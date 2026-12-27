#pragma once
#include "registrars.h"
#include "editor_file_utils.h"
#define /*COMPONENTNAME*/(X) 
	X(todo)

namespace components {
	struct /*componentName*/ : public middle::Serializable{

		template<typename V>
		void reflect/*componentName*/(V& v) {
#define X(f) v(#f, f);
			/*COMPONENTNAME*/(X)
#undef X
		}
	};
}
