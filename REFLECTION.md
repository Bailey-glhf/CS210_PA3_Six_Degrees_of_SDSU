REFLECTION
1) If return index_[name] is returned the program would not error out (with a name that's not in the network) as it should and that's how it traps you. Instead of just looking things up [] it will also add the value if it's missing with a 0. If the program returns 0 (instead of -1), then the name is now an unknown name at vertex 0 (Leon in my network) and Names in index is bigger than our people count, which is why indexOf uses count and at.


2) Kai and Nia have two shortest paths and my program prints Kai -> Luz -> Milo -> Nia. addEdge adds new neighbors at the front of a chain, so Luz (added after) comes before Jade in Kai's chain. BFS visits neighbors in chain order, so Luz gets queued first and reaches Milo first, so Luz becomes Milo's parent.


3) BFS goes out one step at a time, everyone 1 step out in every direction. So the first time it reaches someone it's the shortest friendship path. DFS goes deep down one path first instead of shallow out every path, so it could reach someone the long way around. For example, in a network where Leon is friends with Chris and Claire, and Chris is friends with Claire, DFS from Leon could go Leon -> Chris -> Claire (2 steps) even though Leon -> Claire is 1.


4) One call to degreesOfSeparation is O(V + E) because BFS looks at every person (V) and every friendship(E) once (printing the path is only O(V) so it changes nothing). An average load is O(P + F) cause every lookup in index is O(1) and we only do a couple per line. If every name landed in the same bucket each lookup would be O(P) instead, so load would be about O(P(P + F)).


5) Both are double pointers, so an array of pointers made with new[] that has to be deleted with delete[] to prevent leaks. But adj holds Node<int>* chain heads (the start of one chain of neighbors per person) while choices has Scene<T>* pointers. adj is sized to capacity because it needs one slot per possible person (vertex), and the friendships live in the chains (edges), not in the array.


6) I ran the three questions - Bryan to Grace is 5 steps apart, Chris gets Grace as a suggestion with 2 mutual, and there are 3 friend groups: the main group (Leon, Chris, Ada, Wesker, Carlos, Claire, Ethan, Ashley, Grace, Bryan, Marvin), the vampire group (Alcina and Cassandra), and the group of bad guys I'm actually scared to play against (Nemesis, MisterX, and Licker). I didn't expect is that Chris is the connector for the main group: Carlos, Grace, and Ethan can only be reached through him, so the main group would split without him. Leon is the most popular (5 friends), knew that would happen though, Leon the everyman.