export type Pet = {
	id: number;
	type: string;
	name: string;
	age: number;
	gender: 'M' | 'F';
	procedureTotal: number;
	procedureRemained: number;
};