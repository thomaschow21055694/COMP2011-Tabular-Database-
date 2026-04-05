/* TODO: Implement the functions for the class HashTable */
/* Write your code below */

template <typename T>
HashTable<T>::HashTable(int base_exponent, double max_load_factor):total_size(0),max_load_factor(max_load_factor)
{
    head_node = new TableNode;
    head_node->table_size=0;
    head_node->exponent_size=base_exponent;

    int num_buckets=1<<base_exponent;
    head_node->table = new vector<T>[num_buckets];

    head_node->next=nullptr;
    cur_node=head_node;
}

template <typename T>
HashTable<T>::~HashTable()
{
    TableNode* curr= head_node;

    while(curr != nullptr)
    {
        TableNode* next= curr->next;
        delete[] curr->table;
        delete curr;

        curr=next;
    }
}

template <typename T>
HashTable<T>& HashTable<T>::operator=(const HashTable<T>& other)
{
    if(this != &other)
    {
        //delete created node
        TableNode* curr= head_node;

        while(curr != nullptr)
        {
            TableNode* next= curr->next;
            delete[] curr->table;
            delete curr;

            curr=next;
        }

        //perform deep copy

        head_node = new TableNode;
        head_node->next=nullptr;
        head_node->exponent_size = other.head_node->exponent_size;
        head_node->table_size = other.head_node->table_size;
        int num_buckets = 1<< head_node->exponent_size;
        head_node->table= new vector<T>[num_buckets];
        for( int i=0;i<num_buckets;i++)
        {
            head_node->table[i].insert(head_node->table[i].begin(),other.head_node->table[i].begin(),other.head_node->table[i].end());
        }
        
        total_size = other.total_size;
        max_load_factor = other.max_load_factor;
        if(other.cur_node == other.head_node)
        {
            cur_node = head_node;
        }
        else
        {
            TableNode* curr= head_node;
            TableNode* next_copy=other.head_node->next;
            while(next_copy != nullptr)
            {
                curr->next= new TableNode;
                curr=curr->next;

                curr->exponent_size = next_copy->exponent_size;
                curr->next=nullptr;
                curr->table_size=next_copy->table_size;
                int num_buckets =1<< next_copy->exponent_size;
                curr->table = new vector<T>[num_buckets];
                for(int i=0;i<num_buckets;i++)
                {
                    curr->table[i].insert(curr->table[i].begin(),next_copy->table[i].begin(),next_copy->table[i].end());
                }
                next_copy = next_copy->next;
            }
        }
    }
    return *this;
}


template <typename T>
HashTable<T>::HashTable(const HashTable<T>& other):HashTable(other.head_node->exponent_size,other.max_load_factor)
{
    *this = other;
}

template <typename T>
bool HashTable<T>::exists(const T& value) const
{
    TableNode* curr = head_node;
    while(curr !=  nullptr)
    {
        int num_buckets= 1<<curr->exponent_size;
        int bucket_index= pa3_hash(value)% num_buckets;
        for(int i=0;i<curr->table[bucket_index].size();i++)
        {
            if(curr->table[bucket_index][i] == value)
            {
                return true;
            }
        }
        curr = curr->next;
    }
    return false;
}

template <typename T>
bool HashTable<T>::insert(const T& value)
{
    if(exists(value))
    {
        return false;
    }
    int num_buckets=1<<cur_node->exponent_size;
    if(double(cur_node->table_size)/num_buckets >= max_load_factor)
    {
        cur_node->next = new TableNode;
        TableNode* next = cur_node->next;
        next->exponent_size=cur_node->exponent_size +1 ; 
        next->next =nullptr;
        int num_new_buckets = 1<< next->exponent_size;
        next->table = new vector<T>[num_new_buckets];
        next->table_size =1;

        //insert the new node
        int bucket_index= pa3_hash(value)%num_new_buckets;
        next->table[bucket_index].push_back(value);
        cur_node=next;
    }
    else
    {
        int bucket_index = pa3_hash(value)%num_buckets;
        cur_node->table[bucket_index].push_back(value);
        cur_node->table_size += 1;
    }
    total_size++;
    return true;

}

template <typename T>
bool HashTable<T>::remove(const T& value)
{
    if(!exists(value))
    {
        return false;
    }
    TableNode* prev=nullptr;
    TableNode* curr= head_node;
    while(curr != nullptr)
    {
        int num_buckets= 1<< curr->exponent_size;
        int bucket_index= pa3_hash(value)%num_buckets;
        for(int i=0;i<curr->table[bucket_index].size();i++)
        {
            if(curr->table[bucket_index][i] == value)
            {
                curr->table[bucket_index].erase(curr->table[bucket_index].begin()+i);
                curr->table_size -= 1;
                if(curr->table_size == 0 and curr != head_node)
                {
                    if(curr == cur_node)
                    {
                        cur_node = prev;
                    }
                    prev->next= curr->next;
                    delete[] curr->table;
                    delete curr;

                    

                    
                }
                total_size -= 1;
                return true;

            }
        }
        prev=curr;
        curr=curr->next;
    }
    cout<<"enter remove searching but no found the desired value"<<endl;
    return false;
}

template <typename T>
vector<T> HashTable<T>::to_vector() const
{
    vector<T> result={};
    TableNode* curr= head_node;
    while( curr != nullptr)
    {
        int num_buckets =1<<curr->exponent_size;
        for(int i=0;i<num_buckets;i++)
        {
            result.insert(result.end(),curr->table[i].begin(),curr->table[i].end());
        }
        curr = curr->next;
    }
    return result;
}
