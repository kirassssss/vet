import { useState } from "react";
import { AnimalCard } from "./components/AnimalCard";
import { AddAnimalForm } from "./components/AddAnimalForm";
import type { Animal } from "./types";
import "./App.css";

const initialAnimals: Animal[] = [
  {
    type: "Домашние животные",
    id: 101,
    species: "Кот",
    name: "Кокос",
    age: 3,
    gender: "M",
    procedureTotal: 4,
    procedureRemained: 4,
  },
  {
    type: "Скот",
    id: 102,
    species: "Корова",
    tag: "BY-4920",
    age: 4,
    gender: "F",
    procedureTotal: 2,
    procedureRemained: 2,
  },
  {
    type: "Экзотические животные",
    id: 103,
    species: "Паук",
    name: "Питер",
    age: 1,
    gender: "M",
    procedureTotal: 1,
    procedureRemained: 1,
    temperature: 26,
  },
  {
    type: "Домашние животные",
    id: 104,
    species: "Собака",
    name: "Стрелка",
    age: 6,
    gender: "F",
    procedureTotal: 5,
    procedureRemained: 5,
  },
  {
    type: "Экзотические животные",
    id: 105,
    species: "Черепаха",
    name: "Донателло",
    age: 17,
    gender: "M",
    procedureTotal: 2,
    procedureRemained: 2,
    temperature: 28,
  },
];

export default function App() {
  const [animals, setAnimals] = useState<Animal[]>(initialAnimals);
  function handleAdd(newAnimal: Animal) {
    setAnimals((prev) => [...prev, newAnimal]);
  }
  return (
    <main className="catalog">
      <AddAnimalForm onAdd={handleAdd} />
      {animals.map((animal) => (
        <AnimalCard key={animal.id} animal={animal} />
      ))}
    </main>
  );
}
