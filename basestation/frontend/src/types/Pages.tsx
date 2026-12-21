export const pages = ['Drive', 'Arm', 'Science', 'Excavator', 'PDB'] as const;
export type Page = (typeof pages)[number];
