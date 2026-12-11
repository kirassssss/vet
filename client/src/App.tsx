import { useEffect, useState } from "react";
import { api } from "./api/ApiClient";
import { AnimalCard } from "./components/AnimalCard";
import { AddAnimalForm } from "./components/AddAnimalForm";
import type { Animal } from "./types";
import "./App.css";

export default function App() {
  const [animals, setAnimals] = useState<Animal[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    const controller = new AbortController();
    setLoading(true);

    api
      .get<Animal[]>("/animals.json", controller.signal)
      .then((result) => {
        setAnimals(result);
        setLoading(false);
      })
      .catch((e: unknown) => {
        if (controller.signal.aborted) return;
        setError(e instanceof Error ? e.message : "Неизвестная ошибка");
        setLoading(false);
      });

    return () => controller.abort();
  }, []);

  function handleAdd(newAnimal: Animal) {
    setAnimals((prev) => [...prev, newAnimal]);
  }

  if (loading) return <p>Загрузка...</p>;
  if (error) return <p>Ошибка: {error}</p>;

  return (
    <main className="catalog">
      <AddAnimalForm onAdd={handleAdd} />
      {animals.length === 0 ? (
        <p>Каталог пуст</p>
      ) : (
        animals.map((animal) => <AnimalCard key={animal.id} animal={animal} />)
      )}
    </main>
  );
}
