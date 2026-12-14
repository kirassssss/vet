import { useMemo, useState } from "react";
import { useFetch } from "./hooks/useFetch";
import { ApiError } from "./api/ApiError";
import { AnimalCard } from "./components/AnimalCard";
import { AddAnimalForm } from "./components/AddAnimalForm";
import { ErrorBoundary } from "./components/ErrorBoundary";
import type { Animal } from "./types";
import "./App.css";

const collator = new Intl.Collator("ru");

function formatApiError(e: unknown): string {
  if (e instanceof ApiError) {
    if (e.status === 400) return `Ошибка валидации: ${e.message}`;
    if (e.status === 404) return "Запись не найдена (404)";
    if (e.status === 409) return `Конфликт: ${e.message}`;
    return "Сервер недоступен, попробуйте позже (500)";
  }
  return e instanceof Error ? e.message : "Неизвестная ошибка";
}

// Вспомогательный компонент для проверки ErrorBoundary (раскомментируйте на защите)
function CrashTest() {
  const [boom, setBoom] = useState(false);
  if (boom) throw new Error("Намеренная ошибка рендера");
  return (
    <button type="button" onClick={() => setBoom(true)}>
      Проверить ErrorBoundary
    </button>
  );
}

export default function App() {
  const { data: fetchedAnimals, loading, error } = useFetch<Animal[]>("/animals.json");
  const [addedAnimals, setAddedAnimals] = useState<Animal[]>([]);
  const [search, setSearch] = useState("");
  const [notice, setNotice] = useState<string | null>(null);

  const visible = useMemo(() => {
    const all = [...(fetchedAnimals ?? []), ...addedAnimals];
    const query = search.trim().toLowerCase();
    return all
      .filter((animal) => animal.species.toLowerCase().includes(query))
      .sort((a, b) => collator.compare(a.species, b.species));
  }, [fetchedAnimals, addedAnimals, search]);

  function handleAdd(newAnimal: Animal) {
    try {
      setAddedAnimals((prev) => [...prev, newAnimal]);
      setNotice(null);
    } catch (e) {
      setNotice(formatApiError(e));
    }
  }

  if (loading) return <p>Загрузка...</p>;
  if (error) return <p>Ошибка: {error}</p>;

  return (
    <main className="catalog">
      {notice && <p className="error">{notice}</p>}

      <ErrorBoundary>
        <AddAnimalForm onAdd={handleAdd} />
        <CrashTest />
      </ErrorBoundary>

      <input
        type="search"
        placeholder="Поиск по виду животного..."
        value={search}
        onChange={(e) => setSearch(e.target.value)}
      />

      <ErrorBoundary>
        {visible.length === 0 ? (
          <p>Ничего не найдено</p>
        ) : (
          visible.map((animal) => <AnimalCard key={animal.id} animal={animal} />)
        )}
      </ErrorBoundary>
    </main>
  );
}
