#pragma once

#include <stdexcept>

/// @brief A class representing a doubly linked list node.
/// This class provides methods to manage the links in a doubly linked list,
/// including inserting, deleting, and accessing the next and previous links.
/// It is designed to be used as a base class for more complex data structures.
/// The class is circular, meaning that the next and previous pointers can point to itself,
/// allowing for easy insertion and deletion of nodes without needing to check for null pointers.
class DLink
{
public:
    /// @brief Default constructor initializes the link to point to itself.
    /// This creates a circular link, which is useful for implementing a doubly linked list.
    DLink() noexcept    
        : next{this}, prev{this}
    {
        // empty
    }

    /// @brief Returns a pointer to the next link in the list.
    /// @return A pointer to the next link.
    DLink* get_next() const noexcept
    {
        return next;
    }

    /// @brief Returns a pointer to the previous link in the list.
    /// @return A pointer to the previous link.
    DLink* get_prev() const noexcept
    {
        return prev;
    }

    /// @brief Inserts a new link after this link.
    /// @param link The link to be inserted.
    void insert_next(DLink* link) noexcept
    {
        link->next = this->next;
        link->prev = this;
        this->next->prev = link;
        this->next = link;
    }

    /// @brief Inserts a new link before this link.
    /// @param link The link to be inserted.
    void insert_prev(DLink* link) noexcept
    {
        link->prev = this->prev;
        link->next = this;
        this->prev->next = link;
        this->prev = link;
    }

    /// @brief Deletes this link from the list.
    /// This method removes the link from the list and resets its pointers.
    /// It does not delete the link itself, so it should be used with caution.
    void del() noexcept
    {
        this->prev->next = this->next;
        this->next->prev = this->prev;
        this->reset();
    }

    /// @brief Removes the next link in the list and returns it.
    /// @return A pointer to the removed link.
    DLink* remove_next() noexcept
    {
        DLink* removed = this->next;
        removed->del();
        return removed;
    }

    /// @brief Removes the previous link in the list and returns it.
    /// @return A pointer to the removed link.
    DLink* remove_prev() noexcept
    {
        DLink* removed = this->prev;
        removed->del();
        return removed;
    }

    /// @brief Resets the link to point to itself.
    /// This effectively makes the link empty, as it no longer points to any other links.
    void reset() noexcept
    {
        this->next = this->prev = this;
    }

    /// @brief Checks if the link is empty.
    /// An empty link is one that points to itself, meaning it has no next or previous links.
    /// @return True if the link is empty, false otherwise.
    bool is_empty() const noexcept
    {
        return this->next == this && this->prev == this;
    }

    /// @brief Checks if the link is a unitarian link, meaning it has no next or previous links or
    /// there is only one link in the list being the next and the previous.
    bool is_unitarian_or_empty() const noexcept
    {
        return this->next == this->prev;
    }

    /// @brief  Concatenates another DLink to this link.
    /// @param other The link to be concatenated.
    /// This method appends the other link to the end of this link, effectively merging two lists.
    /// If the other link is empty, this method does nothing.
    /// After concatenation, the other link is reset to an empty state.
    void concat(DLink& other) noexcept
    {
        if (other.is_empty())
        {
            return;
        }

        DLink* first = other.next;
        DLink* last = other.prev;

        first->prev = this->prev;
        last->next = this;

        this->prev->next = first;
        this->prev = last;

        other.reset();
    }

    /// @brief Swaps the contents of this link with another link.
    /// @param other The link to be swapped with this link.
    /// This method exchanges the next and previous pointers of this link with those of the other link.
    /// If both links are empty, the method does nothing.
    /// If one of the links is empty, it takes the contents of the other link.
    /// If both links are non-empty, their contents are exchanged.
    void swap(DLink& other) noexcept
    {
        if (this == &other)
        {
            return;
        }

        if (this->is_empty() && other.is_empty())
        {
            return;
        }

        if (this->is_empty())
        {
            this->next = other.next;
            this->prev = other.prev;
            other.reset();
        }
        else if (other.is_empty())
        {
            other.next = this->next;
            other.prev = this->prev;
            this->reset();
        }
        else
        {
            DLink* this_next = this->next;
            DLink* this_prev = this->prev;
            DLink* other_next = other.next;
            DLink* other_prev = other.prev;

            this->next = other_next;
            this->prev = other_prev;
            other.next = this_next;
            other.prev = this_prev;

            this->next->prev = this;
            this->prev->next = this;
            other.next->prev = &other;
            other.prev->next = &other;
        }
    }

private:
    DLink* next;
    DLink* prev;
};

/// @brief A class representing a doubly linked list node.
/// @tparam T The type of the value stored in the node.
/// This class inherits from DLink and adds a value of type T.
/// It provides methods to access and modify the value stored in the node.
/// The class is designed to be used in conjunction with DList, which manages a collection of DNode objects.
template <typename T>
class DNode : public DLink
{
public:
    /// @brief Default constructor initializes the node with a default value.
    DNode(const T& value) noexcept
        : DLink{}, value{value} 
    {
        // empty
    }

    /// @brief Gets the value stored in the node.
    /// @return A const reference to the value stored in the node.
    const T& get_value() const noexcept
    {
        return value;
    }
    
    /// @brief Gets a reference to the value stored in the node.
    /// @return A reference to the value stored in the node.
    T& get_value() noexcept
    {
        return value;
    }

private:
    T value;
};

/// @brief A class representing a doubly linked list.
/// @tparam T The type of the values stored in the list.
/// This class provides methods to insert, append, remove, and access elements in the list.
/// It also provides an iterator for traversing the list.
/// The list is implemented using DNode objects, which inherit from DLink.
/// The class is designed to be used with C++17 and provides exception handling for empty list operations.
template <typename T>
class DList : public DLink
{
public:
    using Node = DNode<T>;

    /// @brief Default constructor initializes an empty doubly linked list.
    DList() noexcept = default;
    
    /// @brief Destructor cleans up the list by removing all elements.
    ~DList() noexcept
    {
        this->clear();
    }

    /// @brief Removes all elements from the list.
    void clear() noexcept
    {
        while (!this->is_empty())
        {
            this->remove_first();
        }
        num_elements = 0;
    }

    /// @brief Inserts a new value at the beginning of the list.
    /// @param value The value to insert.
    /// @return A reference to the inserted value.
    T& insert(const T& value) noexcept
    {
        Node* new_node = new Node(value);
        this->insert_next(new_node);
        ++num_elements;
        return new_node->get_value();
    }

    /// @brief Appends a new value at the end of the list.
    /// @param value The value to append.
    /// @return A reference to the appended value.
    T& append(const T& value) noexcept
    {
        Node* new_node = new Node(value);
        this->insert_prev(new_node);
        ++num_elements;
        return new_node->get_value();
    }

    /// @brief Removes the first element from the list.
    /// @throws std::underflow_error if the list is empty.
    /// @return The value of the removed element.
    T remove_first()
    {
        if (this->is_empty())
        {
            throw std::underflow_error("List is empty");
        }

        Node* first_node = static_cast<Node*>(this->remove_next());
        T value = first_node->get_value();
        delete first_node;
        --num_elements;
        return value;
    }

    /// @brief Removes the last element from the list.
    /// @throws std::underflow_error if the list is empty.
    /// @return The value of the removed element.
    T remove_last()
    {
        if (this->is_empty())
        {
            throw std::underflow_error("List is empty");
        }

        Node* last_node = static_cast<Node*>(this->remove_prev());
        T value = last_node->get_value();
        delete last_node;
        --num_elements;
        return value;
    }
    
    /// @brief Returns the first element in the list.
    /// @throws std::out_of_range if the list is empty.
    /// @return A const reference to the first element in the list.
    const T& get_first() const
    {
        if (this->is_empty())
        {
            throw std::out_of_range("List is empty");
        }
        return static_cast<const Node*>(this->get_next())->get_value();
    }

    /// @brief Returns the first element in the list.
    /// @throws std::out_of_range if the list is empty.
    /// @return A reference to the first element in the list.
    T& get_first()
    {
        if (this->is_empty())
        {
            throw std::out_of_range("List is empty");
        }
        return static_cast<Node*>(this->get_next())->get_value();
    }

    /// @brief Returns the last element in the list.
    /// @throws std::out_of_range if the list is empty.
    /// @return A const reference to the last element in the list.
    const T& get_last() const
    {
        if (this->is_empty())
        {
            throw std::out_of_range("List is empty");
        }
        return static_cast<const Node*>(this->get_prev())->get_value();
    }

    /// @brief Returns the last element in the list.
    /// @throws std::out_of_range if the list is empty.
    /// @return A reference to the last element in the list.
    T& get_last()
    {
        if (this->is_empty())
        {
            throw std::out_of_range("List is empty");
        }
        return static_cast<Node*>(this->get_prev())->get_value();
    }

    /// @brief Returns the number of elements in the list.
    /// @return The number of elements in the list.
    size_t size() const noexcept
    {
        return num_elements;
    }

    /// @brief A class representing an iterator for the doubly linked list.
    /// This iterator allows traversal of the list and provides access to the elements.
    /// It supports both const and non-const access to the elements.
    /// The iterator can be used in range-based for loops and provides standard iterator functionality.
    class Iterator
    {
    public:
        /// @brief Constructs an iterator for the given list.
        /// @param list The list to iterate over.
        Iterator(DList& _list) noexcept
            : list{_list}, current{list.get_next()} {} 

        /// @brief Checks if the iterator has a current element.
        /// @return True if there is a current element, false otherwise.
        bool has_current() const noexcept
        {
            return this->current != &this->list;
        }

        /// @brief Gets the current element in the iterator.
        /// @throws std::out_of_range if there is no current element.
        /// @return A const reference to the current element.
        const T& get_current() const
        {
            if (!this->has_current())
            {
                throw std::out_of_range("No current element");
            }
            return static_cast<const Node*>(this->current)->get_value();
        }

        /// @brief Gets the current element in the iterator.
        /// @throws std::out_of_range if there is no current element.
        /// @return A reference to the current element.
        T& get_current() 
        {
            if (!this->has_current())
            {
                throw std::out_of_range("No current element");
            }
            return static_cast<Node*>(this->current)->get_value();
        }

        /// @brief Moves the iterator to the next element.
        /// @throws std::out_of_range if there is no current element.
        /// This method advances the iterator to the next element in the list.
        void next() 
        {
            if (!has_current())
            {
                throw std::out_of_range("No current element");
            }
            this->current = this->current->get_next();
        }

        /// @brief Dereferences the iterator to get the current element.
        /// @return A const reference to the current element.
        /// This allows the iterator to be used in a similar way to a pointer.
        const T& operator*() const
        {
            return this->get_current();
        }

        /// @brief Dereferences the iterator to get the current element.
        /// @throws std::out_of_range if there is no current element.
        /// @return A reference to the current element.
        T& operator*()
        {
            return this->get_current();
        }

        /// @brief 
        /// @return 
        const T* operator->()
        {
            return &this->get_current();
        }

        /// @brief Increments the iterator to the next element.
        /// @throws std::out_of_range if there is no current element.
        /// @return A reference to the current element.
        Iterator& operator++() noexcept
        {
            this->next();
            return *this;
        }

        /// @brief Post-increment operator for the iterator.
        /// This allows the iterator to be incremented in a way that returns the previous state.
        /// @return A copy of the iterator before incrementing.
        Iterator operator++(int) noexcept
        {
            Iterator temp = *this;
            this->next();
            return temp;
        }

        /// @brief Checks if two iterators are not equal.
        /// @param other The iterator to compare against.
        /// @return True if the iterators are not equal, false otherwise.
        bool operator!=(const Iterator& other) const noexcept
        {
            return this->current != other.current;
        }

        /// @brief removes the current element from the list.
        /// @throws std::out_of_range if there is no current element.
        /// This method deletes the current element from the list and updates the iterator to point to the next element.
        void del() 
        {
            if (!this->has_current())
            {
                throw std::out_of_range("No current element");
            }

            Node* node = static_cast<Node*>(this->current);
            this->current = this->current->get_next();
            node->del();
            --this->list.num_elements;
        }

        /// @brief Inserts a new element after the current element.
        /// @param value The value to insert.
        void insert_next(const T& value) 
        {
            if (!this->has_current())
            {
                throw std::out_of_range("No current element");
            }

            Node* new_node = new Node(value);
            this->current->insert_next(new_node);
            ++this->list.num_elements;
        }

        /// @brief Inserts a new element before the current element.
        /// @param value The value to append.
        void insert_prev(const T& value) 
        {
            if (!this->has_current())
            {
                throw std::out_of_range("No current element");
            }

            Node* new_node = new Node(value);
            this->current->insert_prev(new_node);
            ++this->list.num_elements;
        }

    protected:
        /// @brief Constructs an iterator for a doubly linked list.
        /// @param list The list to iterate over.
        /// @param current The current node in the iteration.
        Iterator(DList& _list, DLink* current) noexcept
            : list{_list}, current{current} {}

        friend class DList;

    private:
        DList& list;
        DLink* current;
    };

    Iterator begin() const noexcept
    {
        return Iterator(const_cast<DList&>(*this));
    }

    Iterator end() const noexcept
    {
        return Iterator(const_cast<DList&>(*this), const_cast<DList*>(this));
    }

private:
    size_t num_elements = 0;
};