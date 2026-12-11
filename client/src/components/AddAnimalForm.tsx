import { useState, type FormEvent } from "react";
import type { Animal } from "../types";

type Draft = {
  species: string;
  name: string;
  age: number;
  gender: "M" | "F";
  procedureTotal: number;
};

type DraftErrors = Partial<Record<keyof Draft, string>>;

export function AddAnimalForm({ onAdd }: { onAdd: (animal: Animal) => void }) {
  const [form, setForm] = useState<Draft>({
    species: "",
    name: "",
    age: 1,
    gender: "M",
    procedureTotal: 1,
  });
  const [errors, setErrors] = useState<DraftErrors>({});

  function validate(draft: Draft): DraftErrors {
    const next: DraftErrors = {};
    if (!draft.species.trim()) next.species = "Укажите вид животного";
    if (!draft.name.trim()) next.name = "Укажите кличку";
    if (draft.age < 0 || draft.age > 150) next.age = "Возраст вне диапазона";
    if (draft.procedureTotal < 1) next.procedureTotal = "Процедур не меньше 1";
    return next;
  }

  function handleSubmit(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    const found = validate(form);
    setErrors(found);
    if (Object.keys(found).length > 0) return;

    onAdd({
      ...form,
      type: "Домашние животные",
      id: Date.now(),
      procedureRemained: form.procedureTotal,
    });
    setForm({ species: "", name: "", age: 1, gender: "M", procedureTotal: 1 });
  }

  return (
    <form className="form" onSubmit={handleSubmit}>
      <input
        placeholder="Вид (кот, собака...)"
        value={form.species}
        onChange={(e) => { setForm({ ...form, species: e.target.value }); setErrors({}); }}
      />
      {errors.species && <small className="error">{errors.species}</small>}

      <input
        placeholder="Кличка"
        value={form.name}
        onChange={(e) => { setForm({ ...form, name: e.target.value }); setErrors({}); }}
      />
      {errors.name && <small className="error">{errors.name}</small>}

      <input
        type="number"
        placeholder="Возраст"
        value={form.age}
        onChange={(e) => { setForm({ ...form, age: Number(e.target.value) }); setErrors({}); }}
      />
      {errors.age && <small className="error">{errors.age}</small>}

      <select
        value={form.gender}
        onChange={(e) => setForm({ ...form, gender: e.target.value as "M" | "F" })}
      >
        <option value="M">M</option>
        <option value="F">F</option>
      </select>

      <input
        type="number"
        placeholder="Количество процедур"
        value={form.procedureTotal}
        onChange={(e) => { setForm({ ...form, procedureTotal: Number(e.target.value) }); setErrors({}); }}
      />
      {errors.procedureTotal && <small className="error">{errors.procedureTotal}</small>}

      <button type="submit" disabled={Object.keys(errors).length > 0}>
        Добавить
      </button>
    </form>
  );
}
