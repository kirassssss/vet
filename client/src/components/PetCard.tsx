import type { Pet } from "../types";
export function PetCard({ pet }: { pet: Pet }) {
    return (
        <article className= "card" >
        <h2>{ pet.name } </h2>
        <p> { pet.type }, { pet.age }, { pet.gender } </p>
        <p> Осталось: { pet.procedureRemained } из { pet.procedureTotal } процедур </p>
        </article>
    );
}   