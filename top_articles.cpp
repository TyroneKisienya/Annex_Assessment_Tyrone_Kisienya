#include <bits/stdc++.h> // Include necessary headers for C++ standard containers and algorithms
#include <curl/curl.h> // Include the cURL library for making HTTP requests

using namespace std;  // Use the standard namespace to avoid prefixing std:: before standard library names

struct Article {
    string name;   // The article or story title text
    int comments;  // Number of comments for ranking priority
};

// Callback used by libcurl to append response chunks into a string buffer.
size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* output) {
    size_t totalSize = size * nmemb;
    output->append((char*)contents, totalSize);
    return totalSize;
}

// Download the raw JSON page data for a given page number.
string getPageData(int page) {
    CURL* curl;
    CURLcode res;
    string readBuffer;

    string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);

    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

        res = curl_easy_perform(curl);

        curl_easy_cleanup(curl);
    }

    return readBuffer;
}

vector<string> topArticles(int limit) {
    vector<Article> articles;  // Store valid articles found across all pages

    string firstPage = getPageData(1);  // Fetch page 1 to discover how many pages exist

    int total_pages = 0;
    int pos = firstPage.find("\"total_pages\":");

    if(pos != string::npos) {
        pos += 14;  // Move past the key text to the numeric value

        while(firstPage[pos] == ' ') {
            pos++;  // Skip optional whitespace
        }

        while(isdigit(firstPage[pos])) {
            total_pages = total_pages * 10 + (firstPage[pos] - '0');
            pos++;
        }
    }

    // Process each page of the API result
    for(int page = 1; page <= total_pages; page++) {
        string json = getPageData(page);
        int start = 0;

        while(true) {
            int titlePos = json.find("\"title\"", start);
            if(titlePos == string::npos) {
                break;  // No more title fields on this page
            }

            string title = "";
            string story = "";
            int comments = 0;

            int t = json.find(":", titlePos);
            t++;  // Jump to the value after the colon

            while(json[t] == ' ' || json[t] == '\"') {
                t++;  // Skip spaces and opening quote
            }

            if(json.substr(t, 4) != "null") {
                while(json[t] != '\"') {
                    title += json[t];
                    t++;
                }
            }

            int storyPos = json.find("\"story_title\"", titlePos);
            int s = json.find(":", storyPos);
            s++;  // Jump to the value after the colon

            while(json[s] == ' ' || json[s] == '\"') {
                s++;  // Skip spaces and opening quote
            }

            if(json.substr(s, 4) != "null") {
                while(json[s] != '\"') {
                    story += json[s];
                    s++;
                }
            }

            int commentPos = json.find("\"num_comments\"", titlePos);
            int c = json.find(":", commentPos);
            c++;  // Jump to the numeric value

            while(json[c] == ' ') {
                c++;  // Skip whitespace
            }

            if(json.substr(c, 4) != "null") {
                while(isdigit(json[c])) {
                    comments = comments * 10 + (json[c] - '0');
                    c++;
                }
            }

            string finalName = "";
            if(title != "") {
                finalName = title;  // Prefer the title field if present
            } else if(story != "") {
                finalName = story;  // Use story title as fallback
            }

            if(finalName != "") {
                Article a;
                a.name = finalName;
                a.comments = comments;
                articles.push_back(a);  // Add only articles with a valid name
            }

            start = titlePos + 1;  // Continue searching after this title occurrence
        }
    }

    sort(articles.begin(), articles.end(),
        [](Article a, Article b) {
            if(a.comments != b.comments) {
                return a.comments > b.comments;  // Higher comment counts first
            }
            return a.name > b.name;  // Tie-break by lexicographically larger name
        });

    vector<string> answer;
    for(int i = 0; i < limit && i < articles.size(); i++) {
        answer.push_back(articles[i].name);  // Collect top article names up to limit
    }

    return answer;
}
