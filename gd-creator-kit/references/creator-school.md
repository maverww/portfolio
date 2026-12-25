# Level design reference notes (offline)

Это собственная краткая памятка, основанная на принципах Geometry Dash Creator School. Полные уроки: https://github.com/GDCreatorSchool/gdcs2 и https://www.gdcreatorschool.com/. Не копируй чужие уровни из учебных примеров.

## Gameplay
- Главная единица дизайна — осмысленная последовательность действий, а не случайные препятствия. Сначала маршрут, затем препятствия и визуальный ритм.
- Использовать ясные сигналы для обязательных действий; не скрывать важные порталы и опасности. Новый режим вводится там, где игрок успевает понять ориентацию.
- Разнообразие — изменение траекторий, скоростей, размеров, ритма и плотности, а не бессистемное смешивание механик.
- Wave: оцени входной угол, ширину коридора, направление движения, состояние mini и скорость. Сохраняй достаточно места до следующего переключения. Размещай смертельные объекты по обе стороны осмысленной траектории; проверь сложность в реальной игре.

## Decoration
- Выбрать основной визуальный мотив, 2–3 семейства структур и палитру. Поддерживать одинаковый язык деталей и изменять композицию от секции к секции.
- Разделять насыщенность и контраст: фон тихий, коллизии читаемые, акцент у значимой игровой детали.
- Собирать декор слоями: форма, детали, край/акцент, задний план. Избегать однообразного копирования и хаотичного glow.
- Для анимаций сначала зафиксировать конечные состояния и группы, затем проценты/время активации. Проверять каждую цепочку триггеров отдельно.
- Использовать ограниченное число цветов, повторно применять логичные группы, не оставлять бесконечные эффекты активными вне секции.

## Полные материалы
- Gameplay objects: https://github.com/GDCreatorSchool/gdcs2/blob/main/content/docs/guides/gameplay-1/gameplay-objects.md
- Decoration: https://github.com/GDCreatorSchool/gdcs2/blob/main/content/docs/guides/deco-1/creating-decoration.md
- Design elements: https://github.com/GDCreatorSchool/gdcs2/blob/main/content/docs/guides/deco-3/deco-elements.md
- Triggers: https://github.com/GDCreatorSchool/gdcs2/blob/main/content/docs/guides/triggers-1/trigger-intro.md
- Organizing objects: https://github.com/GDCreatorSchool/gdcs2/blob/main/content/docs/guides/the-editor/organizing-objects.md
- Duals: https://github.com/GDCreatorSchool/gdcs2/blob/main/content/docs/guides/gameplay-1/making-duals.md
- Group and object settings: https://github.com/GDCreatorSchool/gdcs2/blob/main/content/docs/guides/the-editor/editing-objects.md
