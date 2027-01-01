#include "GameSimulation.h"

#include <map>

#include "GameConfigManager.h"


void GameCell::Create(const int ID)
{
    const auto& mat = GameConfigManager::GetGameConfigManager().Materials.GetElement(ID);
    Color = ColorStr::GetRandomColor(mat.MinColor, mat.MaxColor, mat.KeepColorProportions);
    Active = true;
    OriginalMaterialID = ID;
    temp = mat.InitialTemperature;

    VelX = 0.f;
    VelY = 0.f;
    Pressure = 0.f;
}

void GameCell::Destroy()
{
    Color = { 0,0,0,255 };
    Active = false;
    Pressure = 0;
}


const Vector2D <GameCell>& GameSimulation::GetGameField() const
{
    return GameField;
}

std::pair<size_t, size_t> GameSimulation::GetGameFieldSize() const
{
    return { GameSizeX, GameSizeY };
}

void GameSimulation::SetGameFieldSize(const int x, const int y)
{
    GameSizeX = x;
    GameSizeY = y;
    GameField.resize(GameSizeX, GameSizeY);
    /* тут была ёлка



    ColorStr green = { 0, 180, 0 };
    ColorStr brown = { 100, 50, 20 };
    ColorStr star = { 255, 215, 0 };

    // 1. Рисуем крону (три треугольных яруса)
    // Перебираем три яруса сверху вниз
    for (int tier = 0; tier < 3; ++tier) {
        int startY = 20 + tier * 15; // Начало яруса по вертикали
        int height = 20;             // Высота каждого яруса

        for (int y = 0; y < height; ++y) {
            int currentY = startY + y;
            // Ширина яруса увеличивается книзу
            int width = 5 + (tier * 8) + y;

            // Рисуем горизонтальную линию для текущего ряда кроны
            for (int x = 50 - width; x <= 50 + width; ++x) {
                GameField(x, currentY).Color = green;
            }
        }
    }

    // 2. Рисуем ствол (коричневый прямоугольник снизу)
    for (int y = 65; y < 85; ++y) {
        for (int x = 46; x <= 54; ++x) {
            GameField(x, y).Color = brown;
        }
    }

    // 3. Рисуем звезду на верхушке (небольшой крестик)
    int cx = 50;
    int cy = 14;

    // Центральное ядро звезды (квадрат 3x3)
    for (int y = cy - 1; y <= cy + 1; ++y) {
        for (int x = cx - 1; x <= cx + 1; ++x) {
            GameField(x, y).Color = star;
        }
    }

    // Длинные главные лучи (крест: вверх, вниз, влево, вправо)
    for (int i = 2; i <= 6; ++i) {
        GameField(cx, cy - i).Color = star; // Вверх
        GameField(cx, cy + i).Color = star; // Вниз
        GameField(cx - i, cy).Color = star; // Влево
        GameField(cx + i, cy).Color = star; // Вправо
    }

    // Дополнительные боковые пиксели для утолщения главных лучей у основания
    GameField(cx - 1, cy - 2).Color = star;
    GameField(cx + 1, cy - 2).Color = star;
    GameField(cx - 1, cy + 2).Color = star;
    GameField(cx + 1, cy + 2).Color = star;
    GameField(cx - 2, cy - 1).Color = star;
    GameField(cx - 2, cy + 1).Color = star;
    GameField(cx + 2, cy - 1).Color = star;
    GameField(cx + 2, cy + 1).Color = star;

    // Диагональные лучи (короче главных для красивой формы)
    for (int i = 2; i <= 4; ++i) {
        GameField(cx - i, cy - i).Color = star; // Северо-запад
        GameField(cx + i, cy - i).Color = star; // Северо-восток
        GameField(cx - i, cy + i).Color = star; // Юго-запад
        GameField(cx + i, cy + i).Color = star; // Юго-восток
    }*/
}

void GameSimulation::SimulationTick()
{
    TecTick++;

    ProcessGravity();

    ProcessDefaultPhysic();


    ProcessLiquidPressure();
    ProcessLiquidMovement();

    NormalizeVelocity();
}

void GameSimulation::ProcessGravity()
{
    auto& config = GameConfigManager::GetGameConfigManager();

    for (auto& i : GameField.GetVector())
    {
        if (i.Active && i.Updating != 1)
        {
            i.Updating = 1;

            auto cat = config.Materials.GetElement(i.OriginalMaterialID).StateCategory;
            if (cat == StateCategoryEnum::solid || cat == StateCategoryEnum::liquid)
                i.VelY += 0.1f;
        }
    }
}

void GameSimulation::ProcessDefaultPhysic()
{
    auto& config = GameConfigManager::GetGameConfigManager();


    bool reverseX = (TecTick & 1);
    int startX = reverseX ? GameSizeX - 1 : 0;
    int endX = reverseX ? -1 : GameSizeX;
    int stepX = reverseX ? -1 : 1;


    for (int y = GameSizeY -1; y >= 0 ; y--)
    {
        for (int x = startX; x != endX; x += stepX)
        {
            auto& tec = GameField(x, y);
            if (!tec.Active || tec.Updating == 2) continue;

            tec.Updating = 2;

            auto& mat = config.Materials.GetElement(tec.OriginalMaterialID);

            if (mat.StateCategory == StateCategoryEnum::unmovable) continue;

            int StepsX = static_cast<int>(tec.VelX);
            int StepsY = static_cast<int>(tec.VelY);

            StepsX += (RandomFloat(x, y, TecTick, 2) < std::abs(tec.VelX - static_cast<float> (StepsX))) * ((tec.VelX > 0) ? 1 : -1);
            StepsY += (RandomFloat(x, y, TecTick, 3) < std::abs(tec.VelY - static_cast<float> (StepsY))) * ((tec.VelY > 0) ? 1 : -1);

            if (StepsX == 0 && StepsY == 0) continue;

            int tecX = x, tecY = y;

            int AbsStepsX = std::abs(StepsX);
            int AbsStepsY = std::abs(StepsY);
            int SignX = (StepsX > 0) ? 1 : -1;
            int SignY = (StepsY > 0) ? 1 : -1;


            int MaxSteps = std::max(AbsStepsX, AbsStepsY);
            float AccumX = 0.0f;
            float AccumY = 0.0f;
            float RatioX = (MaxSteps > 0) ? static_cast<float>(AbsStepsX) / static_cast<float> (MaxSteps) : 0.0f;
            float RatioY = (MaxSteps > 0) ? static_cast<float>(AbsStepsY) / static_cast<float> (MaxSteps) : 0.0f;


            for (int step = 0; step < MaxSteps; step++)
            {
                int NextX = tecX;
                int NextY = tecY;

                AccumX += RatioX;
                AccumY += RatioY;

                if (AccumX >= 1.0f) {
                    NextX += SignX;
                    AccumX -= 1.0f;
                }
                if (AccumY >= 1.0f) {
                    NextY += SignY;
                    AccumY -= 1.0f;
                }


                if (NextX < 0 || NextX >= GameSizeX || NextY < 0 || NextY >= GameSizeY)
                {
                    auto& NewTec = GameField(tecX, tecY);
                    if (NextX < 0 || NextX >= GameSizeX) NewTec.VelX = 0.0f;
                    if (NextY < 0 || NextY >= GameSizeY) NewTec.VelY = 0.0f;
                    break;
                }


                auto& target = GameField(NextX, NextY);
                if (!target.Active)
                {
                    std::swap(GameField(tecX, tecY), target);
                    tecX = NextX;
                    tecY = NextY;
                    continue;
                }

                uint8_t Direction = 0;
                if (NextX != tecX && NextY == tecY) {
                    Direction = (SignX > 0) ? 1 : 3;
                }
                else if (NextY != tecY && NextX == tecX) {
                    Direction = (SignY > 0) ? 0 : 2;
                }
                else {
                    Direction = (AbsStepsY > AbsStepsX) ? ((SignY > 0) ? 0 : 2) : ((SignX > 0) ? 1 : 3);
                }

                float stopping = DoLiteCollision(GameField(tecX, tecY), target, Direction, tecX, tecY, NextX, NextY);
                MaxSteps *= static_cast<int> (stopping);

                if (stopping > 0)
                {
                    std::swap(GameField(tecX, tecY), GameField(NextX, NextY));
                    tecX = NextX;
                    tecY = NextY;
                    continue;
                }
                break;
            }


        }
    }
}

void GameSimulation::ProcessLiquidPressure() {
    auto& config = GameConfigManager::GetGameConfigManager();


    bool reverse = (TecTick & 1);
    int step = reverse ? -1 : 1;

    int startX = reverse ? GameSizeX - 1 : 0;
    int endX = reverse ? 0 : GameSizeX - 1;
    int startY = reverse ? GameSizeY - 2 : 0;
    int endY = reverse ? -1 : GameSizeY - 1;



    for (int y = 0; y < GameSizeY; y++)
    {
        for (int x = startX; x != endX; x += step) {
            auto& tec = GameField(x, y);
            if (!tec.Active || tec.Updating == 4) continue;

            tec.Updating = 4;

            auto& mat = config.Materials.GetElement(tec.OriginalMaterialID);

            if (mat.StateCategory != StateCategoryEnum::liquid) continue;

            GameCell& tecB = GameField(x + step, y);
            auto& matB = config.Materials.GetElement(tecB.OriginalMaterialID);

            if (matB.StateCategory != StateCategoryEnum::liquid && tecB.Active) continue;
            if (tecB.Active) {
                float diff = tec.Pressure - tecB.Pressure;
                diff *= static_cast<float> (step);

                tec.Pressure = std::max (tecB.Pressure, tec.Pressure);
                tecB.Pressure = std::max (tecB.Pressure, tec.Pressure);

                //tec.VelX += diff / mat.Density / 30;
                //tecB.VelX += diff  / matB.Density / 30;
                //
                //
                //
                //tec.MotivationX += diff / mat.Density / 30;
                //tecB.MotivationX += diff / matB.Density / 30;
            }
            else {
                float diff = tec.Pressure;
                diff *= static_cast<float> (step);
                //tec.VelX += diff / mat.Density / 10;
                //
                //
                //tec.MotivationX += diff / mat.Density / 10;
            }
        }
    }


    for (int y = startY; y != endY; y += step) {
        for (int x = 0; x < GameSizeX; x ++) {
            auto& tec = GameField(x, y);
            if (!tec.Active || tec.Updating == 5) continue;

            tec.Updating = 5;

            auto& mat = config.Materials.GetElement(tec.OriginalMaterialID);

            if (mat.StateCategory != StateCategoryEnum::liquid) continue;

            GameCell& tecB = GameField(x, y + 1);
            auto& matB = config.Materials.GetElement(tecB.OriginalMaterialID);

            if (matB.StateCategory != StateCategoryEnum::liquid || !tecB.Active) continue;

            float TargetPressure = tec.Pressure + mat.Density;

            float diff = TargetPressure - tecB.Pressure;

            if (diff > 0)
            {
                tecB.Pressure = TargetPressure;
            }
            else
                tec.Pressure = tecB.Pressure - mat.Density;



            //tec.VelY += diff * 0.0001f;
            //tecB.VelY += diff * 0.0001f;
            //
            //
            //
            //
            //tec.MotivationY += diff * 0.0001f;
            //tecB.MotivationY += diff * 0.0001f;

        }
    }
}

/*void GameSimulation::ProcessLiquidMovement()
{
    auto& config = GameConfigManager::GetGameConfigManager();


    bool reverseX = (TecTick & 1);
    int startX = reverseX ? GameSizeX - 1 : 0;
    int endX = reverseX ? -1 : GameSizeX;
    int stepX = reverseX ? -1 : 1;


    for (int y = GameSizeY - 1; y >= 0; y--)
    {
        for (int x = startX; x != endX; x += stepX)
        {
            auto& tec = GameField(x, y);
            if (!tec.Active /*|| tec.Updating == 7 || tec.Updating == 8#1#) continue;

            tec.Updating = 7;

            auto& mat = config.Materials.GetElement(tec.OriginalMaterialID);

            if (mat.StateCategory != StateCategoryEnum::liquid) continue;

            if (RandomFloat(x, y, TecTick, 7) >0.2f) {
                auto TrySlide = [&](int sign)
                {
                    if (IsOutOfBounds(x + sign, y) || GameField(x + sign, y).Active) return false;
                    std::swap(tec, GameField(x + sign, y));
                    return true;
                };

                int firstSign = RandomFloat(x, y, TecTick, 5) > 0.5f ? 1 : -1;

                if (TrySlide(firstSign) || TrySlide(-firstSign))  continue;
            }

            if (tec.Pressure > mat.Density * 20)
            {
                if (!IsOutOfBounds (x, y - 1) && !GameField(x, y - 1).Active && (IsOutOfBounds(x, y + 1) || GameField(x, y + 1).Active))
                {
                    tec.Pressure *= 0.3f;
                    GameField(x, y - 1).Pressure *= 0.3f;
                    tec.Updating = 8;
                    std::swap(tec, GameField(x, y - 1));


                    int tecX = x, tecY = y;

                    bool OK = true;
                    while (OK)
                    {
                        OK = false;
                        float weight = 0.f;


                        const int dx[4] = { -1, 1,  0, 0 };
                        const int dy[4] = { 0, 0, -1, 1 };

                        GameCell* Cells[4] = { nullptr, nullptr, nullptr, nullptr };

                        for (int i = 0; i < 4; ++i) {
                            int nx = tecX + dx[i];
                            int ny = tecY + dy[i];

                            if (!IsOutOfBounds(nx, ny)/* && GameField(nx, ny).Updating != 8 #1#&& GameField(nx, ny).Active &&
                                config.Materials.GetElement(GameField(nx, ny).OriginalMaterialID).StateCategory == StateCategoryEnum::liquid)
                            {
                                GameCell* cell = &GameField(nx, ny);
                                float delta = (i < 2) ? (cell->MotivationX * -dx[i]) : (cell->MotivationY * -dy[i]);

                                if (delta > 0) {
                                    weight += delta;
                                    Cells[i] = cell;
                                }
                            }
                        }

                        float ticket = RandomFloat(tecX, tecY, TecTick, 4) * weight;

                        for (int i = 0; i < 4; i++)
                        {
                            if (!Cells[i]) continue;
                            auto cell = Cells[i];


                            float delta = (i < 2) ? (cell->MotivationX * -dx[i]) : (cell->MotivationY * -dy[i]);

                            if (ticket <= delta)
                            {
                                int nx = tecX + dx[i];
                                int ny = tecY + dy[i];
                                cell->Updating = 8;
                                std::swap(*cell, GameField(tecX, tecY));

                                tecX = nx;
                                tecY = ny;

                                OK = true;

                                break;
                            }
                            else
                                ticket -= delta;
                        }


                    }


                    continue;
                }


            }

        }
    }



}*/
// БОЛЬШАЯ БЛЁБА


void GameSimulation::ProcessLiquidMovement() {
    auto &config = GameConfigManager::GetGameConfigManager();


    bool reverseX = (TecTick & 1);
    int startX = reverseX ? GameSizeX - 1 : 0;
    int endX = reverseX ? -1 : GameSizeX;
    int stepX = reverseX ? -1 : 1;


    for (int y = GameSizeY - 1; y >= 0; y--) {
        for (int x = startX; x != endX; x += stepX) {
            auto &tec = GameField(x, y);
            if (!tec.Active || tec.Updating == 7 || tec.Updating == 8) continue;

            tec.Updating = 7;

            auto &mat = config.Materials.GetElement(tec.OriginalMaterialID);

            if (mat.StateCategory != StateCategoryEnum::liquid) continue;

            if (RandomFloat(x, y, TecTick, 7) > 0.2f) {
                auto TrySlide = [&](int sign) {
                    if (IsOutOfBounds(x + sign, y) || GameField(x + sign, y).Active) return false;
                    std::swap(tec, GameField(x + sign, y));

                    if (RandomFloat(x, y, TecTick, 8) > 0.6f) {
                        if (!IsOutOfBounds(x + sign*2, y) && !GameField(x + sign*2, y).Active)
                            std::swap(GameField(x + sign, y), GameField(x + sign*2, y));
                    }

                    return true;
                };

                int firstSign = RandomFloat(x, y, TecTick, 5) > 0.5f ? 1 : -1;

                if (TrySlide(firstSign) || TrySlide(-firstSign)) continue;
            }


        }
    }


    Vector2D<size_t> parent(GameSizeX, GameSizeY, 0);
    Vector2D<uint8_t> rank(GameSizeX, GameSizeY, 0);

    auto FindRoot = [&](size_t index) {
        size_t root = index;
        while (parent(root) != root)
            root = parent(root);

        while (parent(index) != index) {
            const size_t next = parent(index);
            parent(index) = root;
            index = next;
        }
        return root;
    };

    auto IsLiquid = [&](const size_t x, const size_t y) {
        const GameCell &cell = GameField(x, y);
        return cell.Active && config.Materials.GetElement(cell.OriginalMaterialID).StateCategory == StateCategoryEnum::liquid;
    };

    auto Unite = [&](const size_t a, const size_t b) {
        size_t rootA = FindRoot(a);
        size_t rootB = FindRoot(b);
        if (rootA == rootB) return;

        if (rank(rootA) < rank(rootB))
            std::swap(rootA, rootB);

        parent(rootB) = rootA;
        if (rank(rootA) == rank(rootB))
            rank(rootA)++;
    };


    for (int y = 0; y < GameSizeY; y++) {
        for (int x = 0; x < GameSizeX; x++) {
            if (!IsLiquid(x, y)) continue;

            const size_t index = parent.GetIndex(x, y);
            parent(index) = index;

            if (x > 0 && IsLiquid(x - 1, y))
                Unite(index, parent.GetIndex(x - 1, y));
            if (y > 0 && IsLiquid(x, y - 1))
                Unite(index, parent.GetIndex(x, y - 1));
        }
    }

    struct Point {
        int x, y;
    };

    size_t cellCount = GameSizeX * GameSizeY;

    struct SurfacePatch {
        size_t component = -1;
        int medianY = 0;
        std::vector<Point> candidates;

        std::vector<std::pair <size_t,size_t>> moveTo;
        size_t scoreSumm = 0;
    };


    Vector2D <size_t> surfaceRoot(GameSizeX, GameSizeY, cellCount);
    Vector2D <uint8_t> onlyDonor(GameSizeX, GameSizeY, 0);


    for (int y = 0; y < GameSizeY; y++) {
        for (int x = 0; x < GameSizeX; x++) {
            if (!IsLiquid(x, y))
                continue;

            const bool airAbove = (y > 0) && !GameField(x, y - 1).Active;
            const bool airLeft = (x > 0) && !GameField(x - 1, y).Active;
            const bool airRight = (x + 1 < GameSizeX) && !GameField(x + 1, y).Active;

            if (!airAbove && !airLeft && !airRight)
                continue;


            surfaceRoot(x, y) = FindRoot(parent.GetIndex(x, y));
        }
    }



    Vector2D <uint8_t> visited(GameSizeX, GameSizeY, 0);
    std::vector<SurfacePatch> patches;
    std::vector<size_t> stack;
    stack.reserve(GameSizeX);

    for (int y = 0; y < GameSizeY; y++)
    {
        for (int x = 0; x < GameSizeX; x++)
        {
            size_t Index = surfaceRoot.GetIndex (x, y);
            size_t component = surfaceRoot (Index);

            if (component == cellCount || visited(Index))
                continue;

            visited(Index) = 1;

            SurfacePatch patch;
            patch.component = component;
            std::vector<int> patchY;
            std::vector<Point> points;

            stack.clear();
            stack.push_back(Index);

            while (!stack.empty())
            {
                size_t current = stack.back();
                stack.pop_back();
                int currentX = static_cast<int> (current % GameSizeX);
                int currentY = static_cast<int> (current / GameSizeX);

                points.push_back({ currentX, currentY });
                patchY.push_back(currentY);

                for (int dy = -1; dy <= 1; dy++)
                {
                    for (int dx = -1; dx <= 1; dx++)
                    {
                        if (dx == 0 && dy == 0)
                            continue;

                        int nextX = currentX + dx;
                        int nextY = currentY + dy;
                        if (IsOutOfBounds(nextX, nextY)) continue;

                        size_t neighbour = surfaceRoot.GetIndex(nextX, nextY);

                        if (visited(neighbour) || surfaceRoot(neighbour) != component) continue;

                        visited(neighbour) = 1;
                        stack.push_back(neighbour);
                    }
                }
            }

            std::sort(patchY.begin(), patchY.end());
            patch.medianY = patchY[patchY.size() / 2];


            std::sort(points.begin(), points.end(), [&](const Point& a, const Point& b)
            {
                if (a.x != b.x)
                    return a.x < b.x;
                const int da = std::abs(a.y - patch.medianY);
                const int db = std::abs(b.y - patch.medianY);
                if (da != db)
                    return da < db;
                return a.y < b.y;
            });

            for (size_t i = 0; i < points.size();) {
                patch.candidates.push_back(points[i]);
                int column = points[i].x;
                while (i < points.size() && points[i].x == column)  i++;
            }

            patches.push_back(std::move(patch));
        }
    }


    std::map <size_t, int> maxHeight;
    std::map <size_t, SurfacePatch> additionalPatches;

    for (int y = 0; y < GameSizeY; y++) {
        for (int x = 0; x < GameSizeX; x++) {
            if (!IsLiquid(x, y))
                continue;
            if (y!=0 && (!GameField (x,y-1).Active || IsLiquid(x, y-1)))
                continue;
            size_t componentIndex = FindRoot (parent.GetIndex(x,y));

            auto [it, inserted] = maxHeight.try_emplace(componentIndex, y);
            if (it->second != y) continue;

            auto & patch = additionalPatches[componentIndex];
            patch.candidates.emplace_back(x,y);
        }
    }

    for (auto& [componentIndex, patch] : additionalPatches) {
        patch.medianY = maxHeight[componentIndex];
        patch.component = componentIndex;
        patches.push_back(std::move(patch));
    }






    for (size_t i = 0; i < patches.size(); ++i) {
        for (size_t j = i + 1; j < patches.size(); ++j) {
            if (patches[i].component != patches[j].component)
                continue;

            int difference = std::abs(patches[i].medianY - patches[j].medianY);
            if (difference < 3)
                continue;

            size_t donorIndex = patches[i].medianY < patches[j].medianY ? i : j;
            size_t receiverIndex = donorIndex == i ? j : i;


            size_t usableWidth = std::min(patches[donorIndex].candidates.size(), patches[receiverIndex].candidates.size());

            size_t score = difference + usableWidth / 2;

            patches[donorIndex].scoreSumm += score;
            patches[donorIndex].moveTo.emplace_back(receiverIndex, score);
        }
    }

    std::vector<uint8_t> donorUsed(GameSizeX, 0);
    std::vector<uint8_t> receiverUsed(GameSizeX, 0);

    for (auto& donorPatch : patches)
    {
        std::ranges::sort (donorPatch.moveTo, std::ranges::greater{}, &std::pair<size_t, size_t>::second);

        for (auto [receiverIndex, tecCost] : donorPatch.moveTo) {

            const SurfacePatch& receiverPatch = patches[receiverIndex];

            size_t selectedComponent = donorPatch.component;

            size_t maxTransfer = (48 * tecCost) / donorPatch.scoreSumm;
            if (maxTransfer <= 0) continue;

            size_t transferCount = std::clamp<size_t>(tecCost, 1, maxTransfer);


            transferCount = std::min(transferCount, std::min(donorPatch.candidates.size(), receiverPatch.candidates.size()));

            if (transferCount <= 0)
                return;

            auto CreateSpacedIndex = [](const size_t i, const size_t total, const size_t count, const size_t phase) -> size_t
            {
                const size_t base = (i * total) / count;
                return (base + phase) % total;
            };

            const size_t donorPhase = static_cast<size_t>(TecTick) % donorPatch.candidates.size();
            const size_t receiverPhase = (static_cast<size_t>(TecTick) * 7u + 3u) % receiverPatch.candidates.size();

            int movedCount = 0;

            for (size_t i = 0; i < transferCount; ++i)
            {
                const size_t donorIndex = CreateSpacedIndex(i, donorPatch.candidates.size(),transferCount, donorPhase);
                const size_t receiverIndex = CreateSpacedIndex(i, receiverPatch.candidates.size(), transferCount, receiverPhase);

                const Point source = donorPatch.candidates[donorIndex];
                const Point destination = receiverPatch.candidates[receiverIndex];

                if (donorUsed[source.x] || receiverUsed[destination.x])
                    continue;

                int destinationY = destination.y - 1;
                if (destinationY < 0 || GameField(destination.x, destinationY).Active) continue;

                std::swap(GameField(source.x, source.y), GameField(destination.x, destinationY));


                GameCell& placed = GameField(destination.x, destinationY);
                placed.VelX = 0.f;
                placed.VelY = 0.f;
                placed.Pressure = 0.f;
                placed.Updating = 8;

                donorUsed[static_cast<size_t>(source.x)] = 1;
                receiverUsed[static_cast<size_t>(destination.x)] = 1;
                ++movedCount;
            }
        }
    }


    for (auto &tecPatch: patches) {
        std::ranges::sort(tecPatch.candidates, std::ranges::less{}, &Point::y);

        if (tecPatch.candidates.size() < 2)
            continue;

        size_t l = 0;
        size_t r = tecPatch.candidates.size() - 1;

        int remind = 10;
        while (l < r && remind > 0) {
            const Point source = tecPatch.candidates[l];
            const Point destination = tecPatch.candidates[r];

            if (destination.y - source.y < 3)
                break;

            if (donorUsed[source.x]) {
                l++;
                continue;
            }
            if (receiverUsed[destination.x]) {
                r--;
                continue;
            }

            int destinationY = destination.y - 1;
            if (destinationY < 0 || GameField(destination.x, destinationY).Active) {
                r--;
                continue;
            }

            std::swap(GameField(source.x, source.y), GameField(destination.x, destinationY));


            GameCell &placed = GameField(destination.x, destinationY);
            placed.VelX = 0.f;
            placed.VelY = 0.f;
            placed.Pressure = 0.f;
            placed.Updating = 8;

            donorUsed[static_cast<size_t>(source.x)] = 1;
            receiverUsed[static_cast<size_t>(destination.x)] = 1;
            r--;
            l++;
            remind--;
        }
    }




}


void GameSimulation::DoCollision(GameCell& a, GameCell& b, const uint8_t direction, int x, int y, const float size)
{

    auto& config = GameConfigManager::GetGameConfigManager();
    auto& AMat = config.Materials.GetElement(a.OriginalMaterialID);
    auto& BMat = config.Materials.GetElement(b.OriginalMaterialID);

    float DensSumm = AMat.Density + BMat.Density;
    if (AMat.Density <= 0.f || BMat.Density <= 0.f) return;

    float nx = 0.f, ny = 0.f;
    switch (direction) {
    case 0: ny = 1.f; break; // a сверху, давит вниз
    case 1: nx = 1.f; break; // a слева, давит вправо
    case 2: ny = -1.f; break; // a снизу, давит вверх
    case 3: nx = -1.f; break; // a справа, давит влево
    default: return;
    }

    float vRelX = a.VelX - b.VelX;
    float vRelY = a.VelY - b.VelY;

    vRelX *= size;
    vRelY *= size;

    if (vRelX * nx <= 0 && vRelY * ny <= 0) return;

    float Bon = (AMat.Bounciness);
    float Sc = (AMat.ScatterFactor + BMat.ScatterFactor) * 0.5f;
    float Fr = (AMat.SurfaceFriction + BMat.SurfaceFriction) * 0.5f;




    if (AMat.Density != BMat.Density)
    {
        if (nx != 0)
        {
            a.VelX -= vRelX;
            b.VelX += vRelX * AMat.Density / BMat.Density;
        }
        else
        {
            a.VelY -= vRelY;
            b.VelY += vRelY * AMat.Density / BMat.Density;
        }
    }
    else
    {
        if (nx != 0)
        {
            a.VelX -= vRelX;
            b.VelX += vRelX;
        }
        else
        {
            a.VelY -= vRelY;
            b.VelY += vRelY;
        }

    }


    if (nx != 0)
    {
        float FrictionY = Fr * vRelX;
        bool vyN = a.VelY >= 0;
        a.VelY = std::max(std::abs(a.VelY) - std::abs(FrictionY), 0.f) * ((vyN) ? 1.f : -1.f);
    }
    else
    {
        float FrictionX = Fr * vRelY;
        bool vxN = a.VelX >= 0;
        a.VelX = std::max(std::abs(a.VelX) - std::abs(FrictionX), 0.f) * ((vxN) ? 1.f : -1.f);
    }


}

float GameSimulation::DoLiteCollision(GameCell& a, GameCell& b, uint8_t direction, int& xA, int& yA, int& xB, int& yB)
{
    int normalX = 0, normalY = 0;
    int tangentX = 0, tangentY = 0;

    switch (direction)
    {
    case 0: normalY = 1; tangentX = 1; break; // A сверху, B снизу
    case 1: normalX = 1; tangentY = 1; break; // A слева, B справа
    case 2: normalY = -1; tangentX = 1; break; // A снизу, B сверху
    case 3: normalX = -1; tangentY = 1; break; // A справа, B слева
    default: return 0.0f;
    }

    auto& config = GameConfigManager::GetGameConfigManager();

    const auto& mat = config.Materials.GetElement(a.OriginalMaterialID);
    const auto& target_mat = config.Materials.GetElement(b.OriginalMaterialID);

    if (mat.StateCategory == StateCategoryEnum::liquid && target_mat.StateCategory == StateCategoryEnum::liquid) return 0;

    if ((target_mat.StateCategory == StateCategoryEnum::liquid || target_mat.StateCategory == StateCategoryEnum::gas)
        && mat.Density > target_mat.Density)
    {
        return 1.f;
    }

    if (target_mat.CanSlide)
    {
        auto TrySlide = [&](int sign)
            {
                const int slideX = xA + tangentX * sign;
                const int slideY = yA + tangentY * sign;
                const int cornerX = slideX + normalX;
                const int cornerY = slideY + normalY;

                if (IsOutOfBounds(slideX, slideY) || GameField(slideX, slideY).Active) return false;
                if (IsOutOfBounds(cornerX, cornerY) || GameField(cornerX, cornerY).Active) return false;

                xB = slideX;
                yB = slideY;

                return true;
            };

        bool firstPositive = RandomFloat(xA, yA + xB + yB, TecTick, 1) > 0.5f;
        int firstSign = firstPositive ? 1 : -1;

        if (TrySlide(firstSign) || TrySlide(-firstSign))
        {
            DoCollision(a, b, direction, xA, yA, 0.3f);
            return 0.7f;

        }
    }


    DoCollision(a, GameField(xB, yB), direction, xA, yA);
    return 0.f;
}




void GameSimulation::NormalizeVelocity()
{
    auto& config = GameConfigManager::GetGameConfigManager();

    for (int y = 0; y < GameSizeY; y++)
    {
        for (int x = 0; x < GameSizeX; x++) {
            auto& i = GameField(x, y);


            if (i.Active && i.Updating != 3)
            {
                i.Updating = 3;

                auto cat = config.Materials.GetElement(i.OriginalMaterialID).StateCategory;
                if (cat == StateCategoryEnum::unmovable)
                {
                    i.VelX = 0;
                    i.VelY = 0;
                }
                else
                {
                    i.VelX *= 0.99;
                    i.VelY *= 0.99;
                    if (std::abs(i.VelX) < 0.01f) i.VelX = 0.f;
                    if (std::abs(i.VelY) < 0.01f) i.VelY = 0.f;

                    if (cat == StateCategoryEnum::liquid)
                    {
                        i.Pressure = std::max (i.Pressure * 0.95f, 0.f);
                    }

                }
            }
        }
    }
}



inline uint32_t GameSimulation::Deterministic_hash(const uint32_t x, const uint32_t y, const uint32_t tick, const uint32_t type) {
   
    uint32_t state = x * 73856093U ^ y * 19349663U ^ tick * 83492791U ^ type * 2654435761U;

    state ^= state >> 16;
    state *= 0x85ebca6b;
    state ^= state >> 13;
    state *= 0xc2b2ae35;
    state ^= state >> 16;

    return state;
}

inline float GameSimulation::RandomFloat(const uint32_t x, const uint32_t y, const uint32_t tick, const uint32_t type = 0)
{
    return static_cast<float>(Deterministic_hash(x, y, tick, type)) / static_cast<float>(UINT32_MAX);
}

inline bool GameSimulation::IsOutOfBounds (const int x, const int y) const
{
    return x < 0 || x >= GameSizeX || y < 0 || y >= GameSizeY;
}