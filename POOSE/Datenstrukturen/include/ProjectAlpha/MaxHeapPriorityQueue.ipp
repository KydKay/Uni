namespace ProjectAlpha {

    // Konstruktor HeapIterator 
    template<typename T>
    MaxHeapPriorityQueue<T>::HeapIterator::HeapIterator(const std::vector<std::pair<T, int>>& heapData)
        : data(heapData) {} // Initialisierungsliste - speichert Referenz auf Heapdaten (Element-Prio-Paare) zum Zugriff darauf
    
    // Prüfen, ob weitere Elemente existieren 
    template<typename T>
    bool MaxHeapPriorityQueue<T>::HeapIterator::hasNext() const {
        return index < data.size(); // Iteration soll nicht über Ende (data.size/Anzahl der Elemente) hinausgehen, gibt true zurück wenn noch ein Element folgt
    }
    
    // Liefert nächstes Element und erhöht Index 
    template<typename T>
    const T& MaxHeapPriorityQueue<T>::HeapIterator::next() {
        if (!hasNext()) {
            throw std::out_of_range("No more elements."); // schützt vor Überschreitung
        }
        return data[index++].first; // gibt erst aktuelles Element zurück und geht dann einen Schritt weiter
    }
    
    // Liefert aktuelle Anzahl der Elemente im Heap 
    template<typename T>
    std::size_t MaxHeapPriorityQueue<T>::size() const {
        return heap.size();
    }
    
    // Liefert das erste Element (höchste Priorität) 
    template<typename T>
    const T& MaxHeapPriorityQueue<T>::firstElement() const {
        if (heap.empty()) throw std::runtime_error("Priority Queue is empty"); // sichert, dass der Heap Elemente enthält
        return heap[0].first; // gibt Wurzel des Heaps zurück
    }
    
    // Fügt ein Element hinzu und stellt Heap-Eigenschaft wieder her 
    template<typename T>
    void MaxHeapPriorityQueue<T>::insert(const T& element, int priority) {
        if (priority < 0) {
            throw std::invalid_argument("Priority must be non-negative."); // sicherstellen, dass logische Priorität angegeben ist
        }
        
        heap.emplace_back(element, priority);     // Neues Paar ans Ende hinzufügen
        heapifyUp(heap.size() - 1);               // Nach oben verschieben, um Heap und richtige Reihenfolge wiederherzustellen
    }
    
    // Entfernt und liefert das Element mit höchster Priorität 
    template<typename T>
    T MaxHeapPriorityQueue<T>::pop_max() {
        if (heap.empty()) throw std::runtime_error("Priority Queue is empty");  // sichert, dass der Heap Elemente enthält
    
        T maxElement = heap[0].first;    // Wurzel speichern
        heap[0] = heap.back();           // Letztes Element an die Wurzel setzen
        heap.pop_back();                 // Letztes Element entfernen
        if (!heap.empty()) {
            heapifyDown(0);              // Nach unten verschieben, um Heap und richtige Reihenfolge wiederherzustellen
        }
        return maxElement;
    }
    
    // Erstellt neuen Iterator für Level-Order Traversierung 
    template<typename T>
    typename Abstract_PriorityQueue<T>::Iterator* MaxHeapPriorityQueue<T>::createIterator() const {
        return new HeapIterator(heap); // neuen HeapIterator auf aktuellen Heap erstellen
    }
    
    // Stellt nach oben die Heap-Eigenschaft her 
    template<typename T>
    void MaxHeapPriorityQueue<T>::heapifyUp(std::size_t index) {
        while (index > 0) {                            // solange nicht bei der Wurzel
            std::size_t parent = (index - 1) / 2;      // Index des Elternelements berechnen
            if (heap[index].second <= heap[parent].second) break;   // Priorität ist kleiner/gleich Eltern -> Heap-Eigenschaft stimmt
            std::swap(heap[index], heap[parent]);      // Elemente tauschen -> Indexelement nach oben
            index = parent;                            // neuen Index speichern, weiter nach oben wandern und wiederholen
        }
    }
    
    // Stellt nach unten die Heap-Eigenschaft her 
    template<typename T>
    void MaxHeapPriorityQueue<T>::heapifyDown(std::size_t index) {
        while (true) {
            std::size_t left = 2 * index + 1;  // Linkes Kind berechnen und speichern
            std::size_t right = 2 * index + 2; // Rechtes Kind berechnen und speichern
            std::size_t largest = index;       // Anfangs aktueller Knoten als größter speichern
    
            // Linkes Kind prüfen
            if (left < heap.size() && heap[left].second > heap[largest].second) {
                largest = left;    // Wenn linkes Kind gültig ist und größer, diesen als neuen größten speichern
            }
            // Rechtes Kind prüfen
            if (right < heap.size() && heap[right].second > heap[largest].second) {
                largest = right;   // Wenn rechtes Kind gültig ist und größer, diesen als neuen größten speichern
            }
            // Wenn beide Kindknoten kleiner sind muss nichts gemacht werden
            if (largest == index) break;
          
            // Wenn größerer Knoten gefunden, tauschen
            std::swap(heap[index], heap[largest]);
            index = largest; // Mit neuem Kind weiterarbeiten
        }
    }
    
    } 
    