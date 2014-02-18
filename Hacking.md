## Contributing to Pandora

The Pandora project was started with the intention to improve data sharing within the neuroscience community and to make data management easier for the scientists. Therefore we encourage everyone to join the project, share ideas or to pass criticism on the project.

### Design patterns

Class hierarchy in Pandora exists in two branches: the interface branch in which all interface classes start with "I" and the templated container branch in which an interface class is passed through as template to the root "ImplContainer" ("implementation container"). On top of both branches follows the actual user API class for interacting with a Pandora entity, e.g. "Block":

Image

The user API classes are however just wrapper / container (as indicated by their inheritance from "ImplContainer") while the actual work is done by the specific implementations (e.g. HDF5). For each user API entity like "Block" an implementation specific entity like "BlockHDF5" exists, that implements the same interface ("IBlock") as "Block". Other then the user API classes these specific implementations inherit only along the interface branch:

Image

When the user calls a method in "Block" the corresponding method is called in "BlockHDF5" - or any other specific implementation, depending on which template parameter "Block" was given.

### Entity relations

The Pandora data entities can have different types of relationships. A Block can have different Sections and Sources, while Sections and Sources can have different "child" Sections or Sources respectively and so on. In general the entities can have 1-n or n-m relationships. 
sub-entities with 1-n relationship are accessible from their parent entity through "getEntity" and "entities" methods, where "Entity" = the name of the entity, e.g. "getSource" and "sources".