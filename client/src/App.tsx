import { useMemo, useState } from "react";
import { useFetch } from "./hooks/useFetch";
import { AnimalCard } from "./components/AnimalCard";
import { AddAnimalForm } from "./components/AddAnimalForm";
import type { Animal } from "./types";
import "./App.css";

const collator = new Intl.Collator("ru");

export default function App() {
  const { data: fetchedAnimals, loading, error } = useFetch<Animal[]>("/animals.json");
  const [addedAnimals, setAddedAnimals] = useState<Animal[]>([]);
  const [search, setSearch] = useState("");

  const visible = useMemo(() => {
    const all = [...(fetchedAnimals ?? []), ...addedAnimals];
    const query = search.trim().toLowerCase();
    return all
      .filter((animal) => animal.species.toLowerCase().includes(query))
      .sort((a, b) => collator.compare(a.species, b.species));
  }, [fetchedAnimals, addedAnimals, search]);

  function handleAdd(newAnimal: Animal) {
    setAddedAnimals((prev) => [...prev, newAnimal]);
  }

  if (loading) return <p>Загрузка...</p>;
  if (error) return <p>Ошибка: {error}</p>;

  return (
    <main className="catalog">
      <AddAnimalForm onAdd={handleAdd} />

      <input
        type="search"
        placeholder="Поиск по виду животного..."
        value={search}
        onChange={(e) => setSearch(e.target.value)}
      />

      {visible.length === 0 ? (
        <p>Ничего не найдено</p>
      ) : (
        visible.map((animal) => <AnimalCard key={animal.id} animal={animal} />)
      )}
    </main>
  );
}
