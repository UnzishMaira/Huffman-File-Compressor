// --- NEW: File Reading Logic (Task 1) ---
document.getElementById('fileInput').addEventListener('change', function(event) {
    const file = event.target.files[0];
    if (!file) return;

    // 1. Update the text next to the button
    document.getElementById('fileName').innerText = "Selected: " + file.name;

    // 2. Read the file and dump it into the textarea
    const reader = new FileReader();
    reader.onload = function(e) {
        document.getElementById('inputText').value = e.target.result;
    };
    reader.readAsText(file);
});

async function runCompression() {
    const text = document.getElementById("inputText").value;
    if(!text) { alert("Please enter text or upload a file!"); return; }

    // Send to C++ Server
    const response = await fetch("/compress", {
        method: "POST",
        body: text
    });

    const data = await response.text();
    // Data format: "BINARY_STRING||CHAR:FREQ:CODE,CHAR:FREQ:CODE,..."
    const parts = data.split("||");
    const binaryStr = parts[0];
    const tableData = parts[1];

    // Update UI
    document.getElementById("binaryOutput").innerText = binaryStr;
    
    // Update Stats
    const origBits = text.length * 8;
    const compBits = binaryStr.length;
    const ratio = ((1 - (compBits/origBits)) * 100).toFixed(2);

    document.getElementById("origSize").innerText = origBits;
    document.getElementById("compSize").innerText = compBits;
    document.getElementById("ratio").innerText = ratio + "%";

    // Build Table
    const tbody = document.querySelector("#codeTable tbody");
    tbody.innerHTML = "";
    
    const rows = tableData.split(",").filter(r => r);
    rows.forEach(row => {
        // split by first and second colon only
        let firstColon = row.indexOf(":");
        let secondColon = row.indexOf(":", firstColon + 1);
        
        let char = row.substring(0, firstColon);
        let freq = row.substring(firstColon + 1, secondColon);
        let code = row.substring(secondColon + 1);

        if(char === " ") char = "Space";
        if(char === "\n") char = "NewLine";

        const tr = `<tr><td>${char}</td><td>${freq}</td><td>${code}</td></tr>`;
        tbody.innerHTML += tr;
    });
}

function downloadFile() {
    const text = document.getElementById("binaryOutput").innerText;
    const blob = new Blob([text], { type: "text/plain" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "encoded_output.txt";
    a.click();
}

async function runDecoding() {
    const binary = document.getElementById("binaryOutput").innerText;
    if(binary === "..." || binary === "") return;

    const response = await fetch("/decompress", {
        method: "POST",
        body: binary
    });
    
    const text = await response.text();
    document.getElementById("decodedOutput").innerText = text;
}