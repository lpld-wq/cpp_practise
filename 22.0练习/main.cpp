#include <iostream>

template <typename T>
class LevelOwner
{
private:
	T* m_owner{};

public:
	explicit LevelOwner(T* owner = nullptr)
		:m_owner(owner)
	{
	}

	~LevelOwner()
	{
		delete m_owner;
	}

	LevelOwner(const LevelOwner&) = delete;

	LevelOwner& operator=(LevelOwner& incoming)
	{
		if (this == &incoming)
		{
			return *this;
		}

		delete m_owner;
		m_owner = incoming.m_owner;
		incoming.m_owner = nullptr;

		return *this;
	}

	bool empty() const
	{
		return m_owner == nullptr;
	}

	const T* get() const
	{
		return m_owner;
	}
};

class LevelData
{
private:
	int m_id{};

public:
	LevelData(int id)
		:m_id{ id }
	{
		std::cout << "load " << m_id << "\n";
	}

	~LevelData()
	{
		std::cout << "unload " << m_id << "\n";
	}
	
	int getId() const
	{
		return m_id;
	}
};

void testCancel(bool cancel)
{
	LevelOwner<LevelData> level(new LevelData(1));

	if (cancel)
	{
		return;
	}

	std::cout << "ready\n";
}

void levelShift()
{
	LevelOwner<LevelData> current(new LevelData(2));
	{
		LevelOwner<LevelData> incoming(new LevelData(1));

		current = incoming;

		std::cout << "incoming: " << (incoming.empty() ? "empty" : "not empty") << "\n";
	}

	std::cout << "current: " << current.get()->getId() << '\n';
}

int main()
{
	int choice{};
	
	if (!(std::cin >> choice))
		return 1;

	if (choice == 0)
		testCancel(true);
	else if (choice == 1)
		levelShift();
	else
		return 1;
	std::cout << "done\n";

	return 0;
}