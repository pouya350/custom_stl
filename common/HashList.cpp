#include "common/HashList.h"
#include "hashNode.h"
#include <hashTable.h>
    namespace polozhuk {
        template class SinglyOrderedList<int>;
        template class SinglyOrderedList<double>;
        template class SinglyOrderedList<std::string>;
        template class SinglyOrderedList<char>;
        template class SinglyOrderedList<bool>;
        template class SinglyOrderedList<float>;
        template <typename T>
        void SinglyOrderedList<T>::swap(SinglyOrderedList& other) noexcept {
            std::swap(head_, other.head_);
            std::swap(tail_, other.tail_);
            std::swap(size_, other.size_);
        }

        template <typename T>
        SinglyOrderedList<T>::SinglyOrderedList() : head_(nullptr), tail_(nullptr), size_(0) {}

        template <typename T>
        SinglyOrderedList<T>::SinglyOrderedList(const T& value)
            : SinglyOrderedList() {
            insert(value);
        }


        template <typename T>
        SinglyOrderedList<T>::SinglyOrderedList(SinglyOrderedList&& other) noexcept
            : head_(other.head_), tail_(other.tail_), size_(other.size_) {
            other.head_ = nullptr;
            other.tail_ = nullptr;
            other.size_ = 0;
        }


        template <typename T>
        SinglyOrderedList<T>::SinglyOrderedList(const SinglyOrderedList<T>& other):
            head_(nullptr), tail_(nullptr), size_(0) {
            try {
                if (other.head_ == nullptr) return;
                Node* last = nullptr;
                for (Node* cur = other.head_; cur!=nullptr; cur = cur->next_) {
                    Node* newNode = new Node(cur->data_);
                    if (!head_) {
                        head_ = newNode;
                    }
                    else {
                        last->next_ = newNode;
                    }
                    last = newNode;
                    size_++;
                }
                tail_ = last;

            } catch (...) {
                clear();
                throw;
            }
        }


        template <typename T>
        SinglyOrderedList<T>& SinglyOrderedList<T>::operator=(const SinglyOrderedList& other) {
            if (this != &other) {
                SinglyOrderedList temp(other);
                this->swap(temp);
            }
            return *this;
        }
        //O(n)


        template <typename T>
        SinglyOrderedList<T>& SinglyOrderedList<T>::operator=(SinglyOrderedList&& other) noexcept {
            if (this != &other) {
                SinglyOrderedList temp(std::move(other));
                this->swap(temp);
            }
            return *this;
        }

        template <typename T>
        void SinglyOrderedList<T>::clear() {
            for (Node* next; head_; head_ = next) {
                next = head_->next_;
                delete head_;
            }
            tail_ = nullptr;
            size_ = 0;
        }


        template <typename T>
        SinglyOrderedList<T>::~SinglyOrderedList() {
            this->clear();
        }



        template <typename T>
        T& SinglyOrderedList<T>::head() {
            return this->head_->data_;
        }


        template <typename T>
        const T& SinglyOrderedList<T>::head() const {
            return head_->data_;
        }


        template <typename T>
        T& SinglyOrderedList<T>::tail() {
            return tail_->data_;
        }


        template <typename T>
        const T& SinglyOrderedList<T>::tail() const {
            return tail_->data_;
        }

        template<typename T>
        typename SinglyOrderedList<T>::Node *SinglyOrderedList<T>::getHead() {
            return head_;
        }

        template<typename T>
        const typename SinglyOrderedList<T>::Node *SinglyOrderedList<T>::getHead() const{
            return head_;
        }


        template<typename T>
        typename SinglyOrderedList<T>::Node *SinglyOrderedList<T>::getTail() {
            return tail_;
        }


        template<typename T>
        const typename SinglyOrderedList<T>::Node *SinglyOrderedList<T>::getTail() const {
            return tail_;
        }

        template <typename T>
        void SinglyOrderedList<T>::removeHead() {
            if (head_==nullptr) {
                return;
            }
            Node* temp = head_;
            head_ = head_->next_;
            if (head_==nullptr) {
                tail_ = nullptr;
            }
            delete temp;
            size_--;
        }

        template <typename T>
        int SinglyOrderedList<T>::size() const {
            return size_;
        }

        template <typename T>
        bool SinglyOrderedList<T>::isEmpty() const {
            return size_ == 0;
        }

        template <typename T>
        void SinglyOrderedList<T>::print() const {
            // Теперь работает вот так!
            for (const auto& item : *this) {
                std::cout << item << " ";
            }
            std::cout << '\n';
        }
        template <typename T>
        bool SinglyOrderedList<T>::isSorted() const {
            if (!head_ || !head_->next_) return true;
            Node* current = head_;
            while (current->next_!=nullptr) {
                if (current->data_ >= current->next_->data_) {
                    return false;
                }
                current = current->next_;
            }
            return true;
        }



        template <typename T>
        bool SinglyOrderedList<T>::search(const T& value) const {
            if ( head_ == nullptr || tail_==nullptr) {
                return false;
            }
            for (Node* cur = head_; cur!=nullptr; cur = cur->next_) {
                if (cur->data_ == value) {
                    return true;
                }
            }
            return false;
        }
        template<typename T>
        T& SinglyOrderedList<T>::find(const T& value) {
            for (Node* cur = head_; cur != nullptr; cur = cur->next_) {
                if (cur->data_ == value) {
                    return cur->data_;
                }
            }
            throw std::out_of_range("Key not found");
        }


        template <typename T>
        void SinglyOrderedList<T>::insert(const T& value) {
            if (search(value) == true) {
                return;
            }
            Node* newNode = nullptr;
            try {
                newNode = new Node(value);
                if (head_ == nullptr) {
                    head_ = newNode;
                    tail_ = newNode;
                    size_++;
                    return;
                }
                if (value < head_->data_) {
                    newNode->next_ = head_;
                    head_ = newNode;
                    size_++;
                    return;
                }
                Node* current = findLowKey(value);
                newNode->next_ = current->next_;
                current->next_ = newNode;
                if (newNode->next_ == nullptr) {
                    tail_ = newNode;
                }
                size_++;
            }
            catch (...) {
                delete newNode;
                throw;
            }
        }



        template <typename T>
        void SinglyOrderedList<T>::insert(T&& value) {
            if (search(value) == true) {
                return;
            }
            Node* newNode = nullptr;
            try {
                newNode = new Node(std::move(value));
                if (head_ == nullptr) {
                    head_ = newNode;
                    tail_ = newNode;
                    size_++;
                    return;
                }
                if (newNode->data_ < head_->data_) {
                    newNode->next_ = head_;
                    head_ = newNode;
                    size_++;
                    return;
                }
                Node* current = findLowKey(newNode->data_);
                newNode->next_ = current->next_;
                current->next_ = newNode;
                if (newNode->next_ == nullptr) {
                    tail_ = newNode;
                }
                size_++;

            }
            catch (...) {
                delete newNode;
                throw;
            }
        }

        template<typename T>
        typename SinglyOrderedList<T>::Node *SinglyOrderedList<T>::findLowKey(const T &key) {
            Node* current = head_;
            while (current->next_ != nullptr && current->next_->data_ < key) {
                current = current->next_;
            }
            return current;
        }

        template<typename T>
        void SinglyOrderedList<T>::removeKey(const T& value) {
            if (head_ == nullptr) {
                return;
            }
            if (head_->data_ == value) {
                removeHead();
                return;
            }
            Node* current = findLowKey(value);
            if (current->next_ != nullptr && current->next_->data_ == value) {
                Node* temp = current->next_;
                current->next_ = temp->next_;
                if (temp == tail_) {
                    tail_ = current;
                }

                delete temp;
                size_--;
            }
        }

        template<typename T>
        bool SinglyOrderedList<T>::operator==(const SinglyOrderedList &other) {
            if (this == &other) {
                return true;
            }
            if (size()!=other.size()) {
                return false;
            }
            Node* current = head_;
            Node* otherCurrent = other.head_;
            while (current != nullptr) {
                if (current->data_ != otherCurrent->data_) {
                    return false;
                }
                current = current->next_;
                otherCurrent = otherCurrent->next_;
            }
            return true;
        }
        template class SinglyOrderedList<HashNode<std::string, int>>;
        template class SinglyOrderedList<HashNode<std::string, double>>;
        template class SinglyOrderedList<HashNode<std::string, float>>;
        template class SinglyOrderedList<HashNode<std::string, bool>>;
        template class SinglyOrderedList<HashNode<std::string, char>>;

        template class SinglyOrderedList<HashNode<std::string, unsigned int>>;
        template class SinglyOrderedList<HashNode<std::string, std::string>>;

        template class SinglyOrderedList<HashNode<int, int>>;
        template class SinglyOrderedList<HashNode<int, double>>;
        template class SinglyOrderedList<HashNode<int, std::string>>;
        template class SinglyOrderedList<HashNode<int, bool>>;
        template class SinglyOrderedList<HashNode<std::string, long long>>;
        template class SinglyOrderedList<HashNode<long long, std::string>>;
        template class SinglyOrderedList<HashNode<char, int>>;
    }