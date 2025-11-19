#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <thread>
#include <iomanip>

using namespace std;


struct HorseModel
{
    string name;
    double speed;     // units per tick
    double position;  // current position

    HorseModel(const string& n, double s)
        : name(n), speed(s), position(0.0) {
    }
};

struct RaceModel
{
    double trackLength;
    vector<HorseModel> horses;

    RaceModel(double length)
        : trackLength(length) {
    }
};


class HorseViewModel
{
    HorseModel* model;
public:
    explicit HorseViewModel(HorseModel* m) : model(m) {}

    const string& getName() const { return model->name; }
    double getSpeed() const { return model->speed; }
    double getPosition() const { return model->position; }

    void advance() { model->position += model->speed; }
};

class RaceViewModel {
    RaceModel model;
    vector<HorseViewModel> horseVMs;
    int winnerIndex;     // -1 means no winner yet
    bool finished;

public:
    explicit RaceViewModel(double trackLength, int numHorses)
        : model(trackLength), winnerIndex(-1), finished(false)
    {
        std::mt19937 rng(static_cast<unsigned>(
            std::chrono::steady_clock::now().time_since_epoch().count()
            ));
        std::uniform_real_distribution<double> speedDist(0.5, 1.5); 
        for (int i = 0; i < numHorses; ++i) 
        {
            string name = "Horse_" + to_string(i + 1);
            double speed = speedDist(rng);
            model.horses.emplace_back(name, speed);
        }
        for (auto& h : model.horses) 
            horseVMs.emplace_back(&h);     
    }

    const vector<HorseViewModel>& getHorses() const 
    {
        return horseVMs;
    }

    double getTrackLength() const
    {
        return model.trackLength;
    }

    bool isFinished() const
    {
        return finished;
    }

    int getWinnerIndex() const 
    {
        return winnerIndex;
    }

    const HorseViewModel& getWinner() const
    {
        return horseVMs[winnerIndex];
    }

    void step() 
    {
        if (finished) return;

        for (size_t i = 0; i < horseVMs.size(); ++i)
        {
            horseVMs[i].advance();

            if (horseVMs[i].getPosition() >= model.trackLength)
            {
                finished = true;
                winnerIndex = static_cast<int>(i);
                break;
            }
        }
    }
};


void printRaceState(const RaceViewModel& race) 
{
    const auto& horses = race.getHorses();
    double trackLen = race.getTrackLength();
    cout << "--------------------------------------------------\n";
    for (size_t i = 0; i < horses.size(); ++i) {
        const auto& h = horses[i];
        double pos = h.getPosition();
        if (pos > trackLen) pos = trackLen;

        int trackWidth = 50;
        int markerPos = static_cast<int>((pos / trackLen) * trackWidth);
        if (markerPos < 0) markerPos = 0;
        if (markerPos > trackWidth) markerPos = trackWidth;

        cout << setw(8) << h.getName() << " |";
        for (int j = 0; j < trackWidth; ++j) 
        {
            if (j == markerPos)
                cout << '>';
            else
                cout << '.';
        }
        cout << "|  pos=" << fixed << setprecision(2) << h.getPosition()
            << " speed=" << setprecision(2) << h.getSpeed()
            << '\n';
    }
    cout << "--------------------------------------------------\n\n";
}


int main()
{
    int numHorses = 5;
    double trackLength = 20.0;  // יחידות מרחק

    RaceViewModel race(trackLength, numHorses);

    cout << "Starting race with " << numHorses
        << " horses. Track length = " << trackLength << "\n\n";

    while (!race.isFinished()) 
    {
        race.step();
        printRaceState(race);
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
    }

    cout << "Race finished!\n";
    const auto& winner = race.getWinner();
    cout << "Winner is: " << winner.getName()
        << " with speed " << fixed << setprecision(2)
        << winner.getSpeed() << "\n";

    return 0;
}
