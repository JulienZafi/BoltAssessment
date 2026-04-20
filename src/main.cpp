#include "Application/App.hpp"

#include <memory>

int main()
{
	std::unique_ptr <Application::Application> app{ std::make_unique<Application::Application>() };

	/*while (!window->ShouldClose())
	{
		window->UpdateTime();
		window->ProcessInput();
		window->startImGUIFrame();

		app->ShowGUI();

		// --------------------
		app->Render(window);

		window->DrawGUI();

		// --------------------

		window->Wait();
	}
	window->Close();*/

	return 0;
}