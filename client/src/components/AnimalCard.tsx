import type { Animal } from "../types";

function assertNever(value: never): never {
  throw new Error(`Необработанный тип: ${JSON.stringify(value)}`);
}
export function AnimalCard({ animal }: { animal: Animal }) {
  switch (animal.type) {
    case "Домашние животные":
      return (
        <article className="card">
          <h2>{animal.species}: {animal.name}</h2>
          <p>Возраст: {animal.age}, пол: {animal.gender}</p>
          <p>Процедур осталось: {animal.procedureRemained} из {animal.procedureTotal}</p>
        </article>
      );
    case "Скот":
      return (
        <article className="card">
          <h2>{animal.species} #{animal.tag}</h2>
          <p>Возраст: {animal.age}, пол: {animal.gender}</p>
          <p>Процедур осталось: {animal.procedureRemained} из {animal.procedureTotal}</p>
        </article>
      );
    case "Экзотические животные":
      return (
        <article className="card">
          <h2>{animal.species}: {animal.name}</h2>
          <p>Температура: {animal.temperature} °C</p>
          <p>Возраст: {animal.age}, пол: {animal.gender}</p>
          <p>Процедур осталось: {animal.procedureRemained} из {animal.procedureTotal}</p>
        </article>
      );
    default:
      return assertNever(animal);
  }
}
