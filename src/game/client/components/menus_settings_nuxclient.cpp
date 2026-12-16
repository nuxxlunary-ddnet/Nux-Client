/* NuxClient feature placeholders. These controls are UI scaffolding only. */
#include "menus.h"

#include <engine/graphics.h>
#include <game/client/ui.h>
#include <game/localization.h>

void CMenus::RenderSettingsNuxClient(CUIRect MainView)
{
	static int s_SubPage = 0;
	static CButtonContainer s_aTabs[4];
	static bool s_aPlaceholderToggles[32]{};
	static int s_InputPreset = 0;
	static CButtonContainer s_aPresetButtons[7];

	const char *apTabs[] = {"Визуал", "Геймплей", "Другое", "Инфо"};
	CUIRect Row, Button, Content;
	MainView.HSplitTop(30.0f, &Row, &MainView);
	float TabWidth = Row.w / 4.0f;
	for(int i = 0; i < 4; ++i)
	{
		Row.VSplitLeft(TabWidth, &Button, &Row);
		if(DoButton_MenuTab(&s_aTabs[i], apTabs[i], s_SubPage == i, &Button, IGraphics::CORNER_ALL))
			s_SubPage = i;
	}
	MainView.HSplitTop(12.0f, nullptr, &MainView);
	MainView.Margin(8.0f, &Content);

	auto Header = [&](const char *pText) {
		Content.HSplitTop(28.0f, &Row, &Content);
		Ui()->DoLabel(&Row, pText, 18.0f, TEXTALIGN_ML);
		Content.HSplitTop(4.0f, nullptr, &Content);
	};
	auto Toggle = [&](const char *pText, int Index) {
		Content.HSplitTop(25.0f, &Row, &Content);
		if(DoButton_CheckBox(&s_aPlaceholderToggles[Index], pText, s_aPlaceholderToggles[Index], &Row))
			s_aPlaceholderToggles[Index] = !s_aPlaceholderToggles[Index];
	};
	auto Note = [&](const char *pText) {
		Content.HSplitTop(22.0f, &Row, &Content);
		Ui()->DoLabel(&Row, pText, 12.0f, TEXTALIGN_ML);
	};

	if(s_SubPage == 0)
	{
		Header("Визуал");
		Toggle("Темы интерфейса", 0);
		Toggle("Настройка UI", 1);
		Toggle("Эффекты хука", 2);
		Toggle("Погода", 3);
		Toggle("Градиенты предметов", 4);
		Toggle("Градиенты ников", 5);
		Toggle("Анимации переходов", 6);
		Toggle("Изменение соотношения сторон", 7);
		Toggle("След курсора", 8);
		Toggle("Значок NUX рядом с никами совместимых клиентов", 9);
	}
	else if(s_SubPage == 1)
	{
		Header("Геймплей — Inputs");
		Toggle("Включить Inputs", 10);
		const char *apPresets[] = {"Fast", "Best", "Saiko", "Delta", "F", "Cloud", "Nux"};
		Content.HSplitTop(30.0f, &Row, &Content);
		for(int i = 0; i < 7; ++i)
		{
			Row.VSplitLeft(Row.w / (7 - i), &Button, &Row);
			if(DoButton_Menu(&s_aPresetButtons[i], apPresets[i], s_InputPreset == i, &Button))
				s_InputPreset = i;
		}
		Note("Пока что это пустышки: переключатели не меняют сетевое поведение.");
		Header("Дополнительные настройки");
		Toggle("Предикшен оффсет", 11);
		Toggle("Saiko Input других", 12);
		Toggle("Subtick Aiming", 13);
		Toggle("Автомаргин", 14);
		Toggle("Input Debounce", 15);
		Toggle("Snap Tap", 16);
		Toggle("Режим горес (молот при ударе)", 17);
		Toggle("Оптимизатор FPS", 18);
		Toggle("Режим производительности (высокий приоритет)", 19);
	}
	else if(s_SubPage == 2)
	{
		Header("Другое");
		Toggle("Focus Mode", 20);
		Toggle("Автоответ при скрытом чате", 21);
		Toggle("Голосовой чат NUX", 22);
		Toggle("Push-to-talk", 23);
		Toggle("Выключить микрофон", 24);
		Toggle("Выключить звук", 25);
	}
	else
	{
		Header("Информация");
		Note("NUX CLIENT — пользовательская модификация DDNet.");
		Note("Разработчики: nuxxlunary и 1!motorollla");
		Note("Все пункты на этой странице пока являются интерфейсными заготовками.");
	}
}
