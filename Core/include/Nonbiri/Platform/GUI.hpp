#pragma once

#include <cstdint>
#include <functional>
#include <vector>

union SDL_Event;

namespace Nonbiri {
	class Renderer;
}

namespace GUI {
	
	using ButtonID = std::size_t;
	
	class Buttons {
		private:
			struct Button;
			std::vector<Button> m_Buttons;
			
			bool pointInRect(float x, float y, const Button& btn) const;

		public:
			Buttons();
			~Buttons(); // destructor
			
			ButtonID createButton(float x, float y, float w, float h, std::function<void()> onClick = nullptr);
			
			void handleButtonEvent(const SDL_Event& e);
			
			void SetPosition(ButtonID id, float x, float y);
			void SetVisible(ButtonID id, bool visible);
			
			void render(Nonbiri::Renderer& renderer) const;
	};
	
}
