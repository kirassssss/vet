import {PetCard} from "./components/PetCard";
import type {Pet} from "./types";

const pets: Pet[] = [
  {id: 101, type: "Кот", name: "Кокос", age: 3, gender: "M", procedureTotal: 4, procedureRemained: 4},
  {id: 102, type: "Черепаха", name: "Донателло", age: 17, gender: "M", procedureTotal: 2, procedureRemained: 2},
  {id: 103, type: "Собака", name: "Стрелка", age: 6, gender: "F", procedureTotal: 5, procedureRemained: 5},
  {id: 104, type: "Паук", name: "Питер", age: 1, gender: "M", procedureTotal: 1, procedureRemained: 1},
  {id: 105, type: "Попугай", name: "Изабелла", age: 2, gender: "F", procedureTotal: 3, procedureRemained: 3},
]

export default function App() {
  return(
    <main className="pets">
      {pets.map(pet => <PetCard key={pet.id} pet={pet} />)}
    </main>
  );
}