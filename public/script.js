document.addEventListener('DOMContentLoaded', () => {
    // Navigation
    const btnStudents = document.getElementById('btn-students');
    const btnReports = document.getElementById('btn-reports');
    const viewStudents = document.getElementById('view-students');
    const viewReports = document.getElementById('view-reports');

    btnStudents.addEventListener('click', () => {
        btnStudents.classList.add('active');
        btnReports.classList.remove('active');
        viewStudents.classList.add('active');
        viewReports.classList.remove('active');
        fetchStudents();
    });

    btnReports.addEventListener('click', () => {
        btnReports.classList.add('active');
        btnStudents.classList.remove('active');
        viewReports.classList.add('active');
        viewStudents.classList.remove('active');
        fetchReports();
    });

    // Modal logic
    const modal = document.getElementById('student-modal');
    const btnAdd = document.getElementById('btn-add-student');
    const btnCancel = document.getElementById('btn-cancel');
    const form = document.getElementById('student-form');
    const modalTitle = document.getElementById('modal-title');
    const searchInput = document.getElementById('search-regno');
    
    let isEditing = false;
    let allStudents = [];

    btnAdd.addEventListener('click', () => {
        isEditing = false;
        modalTitle.textContent = 'Add New Student';
        form.reset();
        document.getElementById('regno').disabled = false;
        modal.classList.add('active');
    });

    btnCancel.addEventListener('click', () => {
        modal.classList.remove('active');
    });

    form.addEventListener('submit', async (e) => {
        e.preventDefault();
        
        const payload = {
            regno: document.getElementById('regno').value,
            name: document.getElementById('name').value,
            cat1: parseInt(document.getElementById('cat1').value),
            cat2: parseInt(document.getElementById('cat2').value),
            fat: parseInt(document.getElementById('fat').value)
        };

        const method = isEditing ? 'PUT' : 'POST';

        try {
            const res = await fetch('/api/students', {
                method: method,
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify(payload)
            });

            const data = await res.json();
            if (res.ok) {
                modal.classList.remove('active');
                fetchStudents();
            } else {
                alert(data.error);
            }
        } catch (err) {
            console.error(err);
            alert('An error occurred.');
        }
    });

    searchInput.addEventListener('input', (e) => {
        const query = e.target.value.toLowerCase();
        renderTable(allStudents.filter(s => s.regno.toLowerCase().includes(query)));
    });

    // API calls
    async function fetchStudents() {
        try {
            const res = await fetch('/api/students');
            allStudents = await res.json();
            
            // Reapply search filter if any
            const query = searchInput.value.toLowerCase();
            renderTable(allStudents.filter(s => s.regno.toLowerCase().includes(query)));
        } catch (err) {
            console.error('Error fetching students:', err);
        }
    }

    async function fetchReports() {
        try {
            const res = await fetch('/api/reports');
            const data = await res.json();
            
            document.getElementById('stat-highest').textContent = data.highest_total;
            document.getElementById('stat-lowest').textContent = data.lowest_total;
            document.getElementById('stat-average').textContent = data.average_total.toFixed(2);
            
            const topperList = document.getElementById('list-toppers');
            topperList.innerHTML = '';
            if (data.toppers.length === 0) {
                topperList.innerHTML = '<li>No data available</li>';
            } else {
                data.toppers.forEach(t => {
                    const li = document.createElement('li');
                    li.textContent = t;
                    topperList.appendChild(li);
                });
            }

            const gradeDist = document.getElementById('grade-dist');
            gradeDist.innerHTML = '';
            for (const [grade, count] of Object.entries(data.grades)) {
                const row = document.createElement('div');
                row.className = 'grade-row';
                row.innerHTML = `<span>Grade ${grade}</span><strong>${count}</strong>`;
                gradeDist.appendChild(row);
            }
            
        } catch (err) {
            console.error('Error fetching reports:', err);
        }
    }

    function renderTable(data) {
        const tbody = document.querySelector('#students-table tbody');
        tbody.innerHTML = '';
        
        data.forEach(s => {
            const tr = document.createElement('tr');
            tr.innerHTML = `
                <td>${s.regno}</td>
                <td>${s.name}</td>
                <td>${s.cat1}</td>
                <td>${s.cat2}</td>
                <td>${s.fat}</td>
                <td><strong>${s.total_marks}</strong></td>
                <td>${s.average.toFixed(2)}</td>
                <td><span class="badge badge-${s.grade}">${s.grade}</span></td>
                <td class="action-links">
                    <button class="btn-edit" onclick="editStudent('${s.regno}')">Edit</button>
                    <button class="btn-del" onclick="deleteStudent('${s.regno}')">Delete</button>
                </td>
            `;
            tbody.appendChild(tr);
        });
    }

    window.editStudent = (regno) => {
        const student = allStudents.find(s => s.regno === regno);
        if (student) {
            document.getElementById('regno').value = student.regno;
            document.getElementById('regno').disabled = true; // Cannot edit RegNo
            document.getElementById('name').value = student.name;
            document.getElementById('cat1').value = student.cat1;
            document.getElementById('cat2').value = student.cat2;
            document.getElementById('fat').value = student.fat;
            
            isEditing = true;
            modalTitle.textContent = 'Edit Student Marks';
            modal.classList.add('active');
        }
    };

    window.deleteStudent = async (regno) => {
        if (confirm(`Are you sure you want to delete student ${regno}?`)) {
            try {
                const res = await fetch('/api/students', {
                    method: 'DELETE',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ regno })
                });
                if (res.ok) {
                    fetchStudents();
                } else {
                    const data = await res.json();
                    alert(data.error);
                }
            } catch (err) {
                console.error(err);
            }
        }
    };

    // Initial fetch
    fetchStudents();
});
