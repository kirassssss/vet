export type Animal = 
	|{
		type: "Домашние животные";
		id: number;
		species: string;
		name: string;
		age: number;
		gender: "M" | "F";
		procedureTotal: number;
		procedureRemained: number;
	}
	|{
		type: "Скот";
		id: number;
		species: string;
		tag: string;
		age: number;
		gender: "M" | "F";
		procedureTotal: number;
		procedureRemained: number;
	}
	|{
		type: "Экзотические животные";
		id: number;
		species: string;
		name: string;
		age: number;
		gender: "M" | "F";
		procedureTotal: number;
		procedureRemained: number;
		temperature: number;
};
