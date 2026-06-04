#include <iostream>
#include <string>
#include <random>
#include <vector>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <functional> // For std::hash
#include <curl/curl.h> // Include libcurl header

using namespace std;

// Function to send email
size_t payloadSource(void *ptr, size_t size, size_t nmemb, void *userp) {
    string *email = static_cast<string *>(userp);
    size_t bufferSize = size * nmemb;

    if (email->empty()) {
        return 0; // End of data
    }

    size_t len = min(bufferSize, email->size());
    memcpy(ptr, email->c_str(), len);
    email->erase(0, len);
    return len;
}

void sendEmail(const string &recipientEmail, const string &voterNIC, const string &password) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *recipients = nullptr;

    curl = curl_easy_init();
    if (curl) {
        string emailMessage =
            "From: Voting System <zamilme143@gmail.com>\r\n"
            "To: " + recipientEmail + "\r\n"
            "Subject: Voter Registration Details\r\n"
            "\r\n"
            "Dear Voter,\r\n"
            "You have been successfully registered to vote.\r\n\r\n"
            "Your NIC: " + voterNIC + "\r\n"
            "Your Password: " + password + "\r\n\r\n"
            "Please keep this information secure.\r\n\r\n"
            "Best regards,\r\n"
            "Election System\r\n"
            "\r\n.\r\n";

        // SMTP setup
        curl_easy_setopt(curl, CURLOPT_URL, "smtp://smtp.gmail.com:587");
        curl_easy_setopt(curl, CURLOPT_USERNAME, "zamilme143@gmail.com");
        curl_easy_setopt(curl, CURLOPT_PASSWORD, "rnyc wxxh wogn rhdf");
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, "<zamilme143@gmail.com>");
        recipients = curl_slist_append(recipients, ("<" + recipientEmail + ">").c_str());
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Set email content and callback
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, payloadSource);
        curl_easy_setopt(curl, CURLOPT_READDATA, &emailMessage);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L); // For debugging
curl_easy_setopt(curl, CURLOPT_CAINFO, "C:\Users\HP\OneDrive\Desktop\curl-8.11.0_2-win64-mingw\bin\curl-ca-bundle.crt");

        // Perform the email sending
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            cerr << "Email sending failed: " << curl_easy_strerror(res) << endl;
        } else {
            cout << "Email sent successfully to " << recipientEmail << endl;
        }

        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    } else {
        cerr << "Failed to initialize CURL" << endl;
    }
}





class Voter {
private:
    double nic;
    size_t hashedPassword; // Store the hashed password
    bool vote;

public:
    Voter() : nic(0), hashedPassword(0), vote(false) {}

    void setNic(double n) {
        nic = n;
    }

    double getNic() const {
        return nic;
    }

    void setHashedPassword(size_t hash) {
        hashedPassword = hash;
    }

    size_t getHashedPassword() const {
        return hashedPassword;
    }

    void generatePassword(mt19937 &generator) {
        const string characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                  "abcdefghijklmnopqrstuvwxyz"
                                  "0123456789";
        uniform_int_distribution<int> distribution(0, characters.size() - 1);
        string password = "";
        for (int i = 0; i < 8; i++) {
            password += characters[distribution(generator)];
        }

        std::hash<string> hasher;
        hashedPassword = hasher(password);

        cout << "Generated Password: " << password << " (store this securely)\n";
    }

    bool validatePassword(const string &enteredPassword) const {
        std::hash<string> hasher;
        return hashedPassword == hasher(enteredPassword);
    }

    bool hasVoted() const {
        return vote;
    }

    void castVote() {
        vote = true;
    }
};

class Candidate {
public:
    string name;
    int votes;

    Candidate(string n) : name(n), votes(0) {}

    void incrementVote() {
        votes++;
    }

    string getName() const {
        return name;
    }

    int getVotes() const {
        return votes;
    }
};

void loadVoters(vector<Voter> &voters) {
    voters.clear();
    ifstream inFile("voters.txt");
    if (inFile.is_open()) {
        double nic;
        size_t hashedPassword;
        bool hasVoted;
        while (inFile >> nic >> hashedPassword >> hasVoted) {
            Voter v;
            v.setNic(nic);
            v.setHashedPassword(hashedPassword);
            if (hasVoted) {
                v.castVote();
            }
            voters.push_back(v);
        }
        inFile.close();
    }
}

void saveVoters(const vector<Voter> &voters) {
    ofstream outFile("voters.txt");
    if (outFile.is_open()) {
        for (const auto &voter : voters) {
            outFile << voter.getNic()  << " " << voter.getHashedPassword() << " " << voter.hasVoted() << "\n";
        }
        outFile.close();
    } else {
        cout << "Error: Unable to open voters file for writing.\n";
    }
}

void loadCandidates(vector<Candidate> &candidates) {
    candidates.clear();
    ifstream inFile("candidates.txt");
    if (inFile.is_open()) {
        string name;
        while (getline(inFile, name)) {
            if (!name.empty()) {
                candidates.emplace_back(name);
            }
        }
        inFile.close();
    }
}

void saveVotes(const vector<Candidate> &candidates) {
    ofstream outFile("final_result.txt");
    if (outFile.is_open()) {
        for (const auto &candidate : candidates) {
            outFile << candidate.getName() << "," << candidate.getVotes() << "\n";
        }
        outFile.close();
    } else {
        cout << "Error: Unable to save results to final_result.txt\n";
    }
}

void addNewVoter(vector<Voter> &voters, mt19937 &generator) {
    Voter newVoter;
    double nic;
    string email;

    cout << "Enter voter NIC number: ";
    cin >> nic;
    cout << "Enter voter's email address: ";
    cin >> email;

    // Check if NIC already exists
    auto it = find_if(voters.begin(), voters.end(), [nic](const Voter &v) {
        return v.getNic() == nic;
    });

    if (it != voters.end()) {
        cout << "Voter with NIC " << nic << " is already registered.\n";
        return;
    }

    newVoter.setNic(nic);
    string password = ""; // Generate a plaintext password
    {
        const string characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                  "abcdefghijklmnopqrstuvwxyz"
                                  "0123456789";
        uniform_int_distribution<int> distribution(0, characters.size() - 1);
        for (int i = 0; i < 8; i++) {
            password += characters[distribution(generator)];
        }

        std::hash<string> hasher;
        newVoter.setHashedPassword(hasher(password));
    }

    voters.push_back(newVoter);

    saveVoters(voters);

    // Send the email
    sendEmail(email, to_string(nic), password);

    cout << "New voter added with NIC: " << nic << "\n";
    cout << "Password has been sent to the voter's email: " << email << "\n";
}


void deleteVoter(vector<Voter> &voters) {
    double nic;
    cout << "Enter NIC of voter to be deleted: ";
    cin >> nic;

    auto it = remove_if(voters.begin(), voters.end(), [nic](const Voter &v) {
        return v.getNic() == nic;
    });

    if (it != voters.end()) {
        voters.erase(it, voters.end());
        saveVoters(voters);
        cout << "Voter with NIC " << nic << " has been deleted.\n";
    } else {
        cout << "Voter not found.\n";
    }
}

void addNewCandidate(vector<Candidate> &candidates) {
    string name;
    cout << "Enter new candidate name: ";
    cin.ignore();
    getline(cin, name);
    candidates.emplace_back(name);

    ofstream outFile("candidates.txt", ios::app);
    if (outFile.is_open()) {
        outFile << name << "\n";
        outFile.close();
        cout << "New candidate added: " << name << endl;
    } else {
        cout << "Error: Unable to open candidates file.\n";
    }
}

void displayCandidates(const vector<Candidate> &candidates) {
    cout << "\nList of Candidates:\n";
    for (const auto &candidate : candidates) {
        cout << "Candidate: " << candidate.getName() << ", Votes: " << candidate.getVotes() << endl;
    }
}

void displayResults(const vector<Candidate> &candidates) {
    cout << "\nVoting Results:\n";
    for (const auto &candidate : candidates) {
        cout << "Candidate: " << candidate.getName() << ", Votes: " << candidate.getVotes() << endl;
    }

    saveVotes(candidates);
}

void adminMenu(vector<Voter> &voters, vector<Candidate> &candidates, mt19937 &generator) {
    int choice;
    do {
        cout << "\nAdmin Menu:\n1. Add New Voter\n2. Delete Voter\n3. Add New Candidate\n4. View Candidates\n5. View Results\n6. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 6.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addNewVoter(voters, generator);
                break;
            case 2:
                deleteVoter(voters);
                break;
            case 3:
                addNewCandidate(candidates);
                break;
            case 4:
                displayCandidates(candidates);
                break;
            case 5:
                displayResults(candidates);
                break;
            case 6:
                cout << "Exiting admin menu...\n";
                break;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 6.\n";
        }
    } while (choice != 6);
}

void vote(vector<Voter> &voters, vector<Candidate> &candidates) {
    double nic;
    string password;

    cout << "Enter your NIC: ";
    cin >> nic;
    cout << "Enter your password: ";
    cin >> password;

    auto it = find_if(voters.begin(), voters.end(), [nic](Voter &v) {
        return v.getNic() == nic;
    });

    if (it != voters.end()) {
        if (it->hasVoted()) {
            cout << "You have already voted.\n";
            return;
        }
        if (!it->validatePassword(password)) {
            cout << "Invalid password.\n";
            return;
        }

        cout << "Choose a candidate to vote for:\n";
        for (size_t i = 0; i < candidates.size(); ++i) {
            cout << i + 1 << ". " << candidates[i].getName() << endl;
        }

        int choice;
        cin >> choice;

        if (cin.fail() || choice <= 0 || choice > candidates.size()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid candidate choice.\n";
            return;
        }

        candidates[choice - 1].incrementVote();
        it->castVote();
        cout << "Vote cast successfully.\n";

        saveVotes(candidates);
    } else {
        cout << "Invalid NIC or voter not found.\n";
    }
}

bool checkAdminKeyword(const string &keyword) {
    ifstream inFile("admin.txt");
    string storedKeyword;

    if (inFile.is_open()) {
        getline(inFile, storedKeyword); // Read the admin keyword from the file
        inFile.close();
    } else {
        cout << "Error: Unable to open admin.txt. Please ensure the file exists.\n";
        return false;
    }

    return keyword == storedKeyword;
}

int main() {
    vector<Voter> voters;
    vector<Candidate> candidates;
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    mt19937 generator(seed);

    loadVoters(voters);
    loadCandidates(candidates);

    while (true) {
        string inputKeyword;
        cout << "\nWelcome to the Electronic Voting System\n";
        cout << "Press Enter to continue or enter the admin keyword: ";
        getline(cin, inputKeyword);

        if (!inputKeyword.empty() && checkAdminKeyword(inputKeyword)) {
            adminMenu(voters, candidates, generator);
        } else if (inputKeyword.empty()) {
            vote(voters, candidates);
        } else {
            cout << "Invalid admin keyword. Please try again.\n";
        }
    }


    return 0;
}
