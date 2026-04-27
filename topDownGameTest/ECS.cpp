#include "ECS.h"

entity createEntity()
{
	//entity_count++;
	//std::cout << "Created an entity, current number of entities: " << entity_count << "\n";
	return 1;
}

bool touchingAnything(registry& reg, entity e, int number_of_entites)
{
	if (!reg.hitboxes.contains(e))
	{
		std::cout << "WARNING: attempting to check collisions without a valid hitbox.\n";
		return 0;
	}
	else
	{
		bool freaky = false;
		for (int i = 1; i <= number_of_entites; i++)
		{
			if (reg.hitboxes.contains(i) and i != e)
			{
				freaky += reg.hitboxes[e].box.getGlobalBounds().intersects(reg.hitboxes[i].box.getGlobalBounds());
			}
		}
		return freaky;
	}
}

void deleteEntity(registry& reg, entity e)
{
	if (reg.sprites.contains(e))
	{
		reg.sprites.erase(e);
	}
	if (reg.transforms.contains(e))
	{
		reg.transforms.erase(e);
	}
	if (reg.movement_comps.contains(e))
	{
		reg.movement_comps.erase(e);
	}
	if (reg.interaction_comps.contains(e))
	{
		reg.interaction_comps.erase(e);
	}
	if (reg.interacter_comps.contains(e))
	{
		reg.interacter_comps.erase(e);
	}
	//entity_count--;
	//std::cout << "Deleted an entity, current number of entities: " << entity_count << "\n";
}