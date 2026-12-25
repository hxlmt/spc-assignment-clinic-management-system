#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <functional>
#include "../clinic_shared.h"
#include "../input_utils.h"
#include "../patient_module.h"
#include "../consultation_medicine.h"
#include "../billing_report.h"
#include "../login_module.h"

void bookAppointment(std::vector<Appointment>&,std::vector<Patient>&);
void cancelAppointment(std::vector<Appointment>&);
void rescheduleAppointment(std::vector<Appointment>&);
void getNextPatientInQueue(std::vector<Appointment>&);
void manageQueue(std::vector<Appointment>&,std::vector<Patient>&);
bool checkSlotAvailability(const std::vector<Appointment>&,int,std::string,std::string);

void require(bool condition,const std::string& message) {
    if(!condition) throw std::runtime_error(message);
}
std::string day(int offset=0) {
    time_t value=time(nullptr)+offset*24*60*60;
    std::ostringstream out; out<<std::put_time(localtime(&value),"%d/%m/%Y"); return out.str();
}
void input(const std::string& text,const std::function<void()>& action) {
    std::istringstream stream(text);
    auto* old=std::cin.rdbuf(stream.rdbuf()); std::cin.clear();
    try {action();} catch(...) {std::cin.rdbuf(old);std::cin.clear();throw;}
    std::cin.rdbuf(old);std::cin.clear();
}
std::string capture(const std::function<void()>& action) {
    std::ostringstream out; auto* old=std::cout.rdbuf(out.rdbuf());
    try {action();} catch(...) {std::cout.rdbuf(old);throw;}
    std::cout.rdbuf(old);std::cout<<out.str();return out.str();
}
Consultation sample() {
    return {9901,1001,101,"General","Demo case",day(),"None",{{3001,"Paracetamol 500mg",1}}};
}
int main(int argc,char**argv) {
    std::string scenario=argc>1?argv[1]:"flow";
    try {
        seedSharedData();
        if(scenario=="duplicate-bill") {
            auto c=sample(); generateBill(billRecords,patients[0],c,'N');
            generateBill(billRecords,patients[0],c,'N');
            require(billRecords.size()==1,"Duplicate consultation was billed twice");
        } else if(scenario=="cash-rounding") {
            auto c=sample(); generateBill(billRecords,patients[0],c,'N');
            require(std::abs(billRecords[0].totalAmount-47.91)<0.000001,"Total not rounded to cents");
            require(processPayment(billRecords[0],47.91,'C'),"Exact displayed cash amount rejected");
        } else if(scenario=="latest-consultation") {
            consultations={{9101,1001,101,"General","Recent","20/01/2026","None",{}},
                           {9102,1001,101,"General","Older","10/01/2026","None",{}}};
            require(findLatestConsultation(consultations,1001)==0,"Latest consultation uses insertion order");
        } else if(scenario=="unpaid-revenue") {
            auto c=sample();generateBill(billRecords,patients[0],c,'N');
            auto output=capture([&]{generateDailyReport(billRecords,day());});
            require(output.find("Total Revenue         : RM 0.00")!=std::string::npos,"Unpaid bill counted as revenue");
            output=capture([&]{generateStatisticsReport(billRecords,consultations,3);});
            require(output.find("Total Revenue     : RM 0.00")!=std::string::npos,"Summary counts unpaid revenue");
        } else if(scenario=="expired-stock") {
            medicines[0].expiryDate="01/01/2020";
            require(!checkStockAvailability(medicines,3001,1),"Expired inventory accepted");
            medicines[0].expiryDate="invalid";
            require(!checkStockAvailability(medicines,3001,1),"Malformed expiry accepted");
        } else if(scenario=="seed-dates") {
            for(const auto& med:medicines)require(isValidDate(med.expiryDate),"Malformed seed expiry");
            auto first=patients[0].patientID;seedSharedData();
            require(patients[0].patientID==first,"Repeated seed breaks ID references");
        } else if(scenario=="queue-status") {
            input("1\n1\n",[&]{getNextPatientInQueue(appointments);});
            require(appointments[0].status=="In Progress","Calling patient prematurely completes appointment");
            input("1001\n101\nDemo case\n"+day()+"\nNone\n\n",[&]{recordConsultation(consultations,patients);});
            require(appointments[0].status=="Completed","Recorded consultation did not complete appointment");
        } else if(scenario=="billed-prescription") {
            auto c=sample();consultations.push_back(c);generateBill(billRecords,patients[0],c,'N');
            int stock=medicines[0].quantity;
            input("9901\n0\n3001\n1\nN\n\n",[&]{prescribeMedicine(consultations,medicines,patients,doctors);});
            require(medicines[0].quantity==stock,"Billed consultation prescription was changed");
        } else if(scenario=="missing-price") {
            auto c=sample();c.prescribedMedicines[0].medicineID=99999;
            generateBill(billRecords,patients[0],c,'N');
            require(billRecords.empty(),"Missing medicine silently priced at zero");
        } else if(scenario=="prescription-expiry") {
            consultations.push_back(sample());medicines[0].expiryDate="01/01/2020";
            int before=medicines[0].quantity;
            input("9901\n0\n3001\n0\n",[&]{prescribeMedicine(consultations,medicines,patients,doctors);});
            require(medicines[0].quantity==before,"Expired prescription changed stock");
            require(consultations.back().prescribedMedicines.size()==1,"Expired item added to prescription");
        } else if(scenario=="appointment-changes") {
            input("1001\n"+day(1)+"\n1\n1\n",[&]{bookAppointment(appointments,patients);});
            int id=appointments.back().appointmentID;
            input(std::to_string(id)+"\n"+day(2)+"\n2\n",[&]{rescheduleAppointment(appointments);});
            require(appointments.back().appointmentDate==day(2),"Reschedule date not saved");
            input(std::to_string(id)+"\n1\n",[&]{cancelAppointment(appointments);});
            auto ap=appointments.back();
            require(ap.status=="Cancelled","Appointment not cancelled");
            require(checkSlotAvailability(appointments,ap.doctorID,ap.appointmentDate,ap.timeSlot),"Cancelled slot not released");
            auto count=appointments.size();
            input("0\n",[&]{bookAppointment(appointments,patients);});
            require(appointments.size()==count,"Cancelled booking saved");
        } else if(scenario=="inventory-management") {
            input("Demo Inventory\n10\n1.25\n"+day(365)+"\n\n",[&]{addNewMedicine(medicines);});
            int id=medicines.back().medicineID;
            input(std::to_string(id)+"\n5\n\n",[&]{updateMedicineStock(medicines);});
            require(medicines.back().quantity==15,"Stock increment failed");
            input(std::to_string(id)+"\nY\n\n",[&]{deleteMedicine(medicines);});
            require(findMedicineIndex(medicines,id)==-1,"Unused medicine not deleted");
            auto count=medicines.size();
            input("3001\n",[&]{deleteMedicine(medicines);});
            require(medicines.size()==count,"Referenced medicine deleted");
        } else if(scenario=="staff-registration") {
            input("demo_staff\nDemo123\n\n",registerUser);
            require(login(staffList,"demo_staff","Demo123"),"New staff login failed");
            require(!login(staffList,"demo_staff","wrong"),"Wrong staff password accepted");
            auto count=staffList.size();input("demo_staff\n0\n",registerUser);
            require(staffList.size()==count,"Duplicate staff account added");
        } else if(scenario=="payment-validation") {
            auto c=sample();generateBill(billRecords,patients[0],c,'M');
            require(std::abs(billRecords[0].totalAmount-45.53)<0.000001,"Member calculation mismatch");
            require(!processPayment(billRecords[0],-1,'C'),"Negative cash accepted");
            require(!processPayment(billRecords[0],50,'X'),"Invalid method accepted");
            require(!billRecords[0].isPaid,"Failed payment changed bill");
            require(processPayment(billRecords[0],45.53,'D'),"Debit simulation rejected");
        } else if(scenario=="flow") {
            require(login(staffList,"admin","123456"),"Seed login failed");
            require(!login(staffList,"admin","wrong"),"Wrong password accepted");
            input("060101-00-0000\nDemo Patient\n20\nF\n0100000000\nNone\n\n",registerNewPatient);
            int patientID=patients.back().patientID;
            require(searchPatientByIC("060101-00-0000")==static_cast<int>(patients.size())-1,"Patient registration failed");
            input("060101-00-0000\n5\n0190000000\n\n",updatePatientInfo);
            require(patients.back().phone=="0190000000","Patient update failed");
            input(std::to_string(patientID)+"\n"+day(1)+"\n1\n1\n",[&]{bookAppointment(appointments,patients);});
            require(appointments.back().patientID==patientID,"Appointment not booked");
            auto ap=appointments.back();
            require(!checkSlotAvailability(appointments,ap.doctorID,ap.appointmentDate,ap.timeSlot),"Booked slot not reserved");
            input(std::to_string(patientID)+"\n101\nDemo diagnosis\n"+day(1)+"\nNone\n\n",[&]{recordConsultation(consultations,patients);});
            int consultID=consultations.back().consultationID;
            medicines[0].expiryDate=day(365);
            int oldStock=medicines[0].quantity;
            input(std::to_string(consultID)+"\n0\n3001\n5\nN\n\n",[&]{prescribeMedicine(consultations,medicines,patients,doctors);});
            require(medicines[0].quantity==oldStock-5,"Prescription did not deduct stock");
            require(consultations.back().prescribedMedicines.size()==1,"Prescription not saved");
            input(std::to_string(patientID)+"\n0\n",[&]{viewMedicalHistory(consultations,patients);});
            generateBill(billRecords,patients.back(),consultations.back(),'N');
            require(billRecords.size()==1,"Bill not saved");
            require(std::abs(billRecords[0].totalAmount-48.76)<0.000001,"Bill amount mismatch");
            require(!processPayment(billRecords[0],1.0,'C'),"Insufficient payment accepted");
            require(processPayment(billRecords[0],50.0,'C'),"Cash payment failed");
            require(std::abs(billRecords[0].changeGiven-1.24)<0.000001,"Change mismatch");
            require(!processPayment(billRecords[0],50.0,'C'),"Duplicate payment accepted");
            printReceipt(billRecords[0]);generateDailyReport(billRecords,day(1));
            for(int report=1;report<=4;++report)generateStatisticsReport(billRecords,consultations,report);
            require(searchBillingRecord(billRecords,4001)==0,"Bill search failed");
            auto second=consultations.back();second.consultationID=9990;
            generateBill(billRecords,patients.back(),second,'S');
            require(processPayment(billRecords.back(),billRecords.back().totalAmount,'D'),"Debit simulation failed");
            require(!checkStockAvailability(medicines,3001,999999),"Insufficient inventory accepted");
            require(isValidDate("29/02/2028")&&!isValidDate("29/02/2027"),"Date validation failed");
        } else { throw std::runtime_error("Unknown scenario"); }
        std::cout<<"\nTEST PASS: "<<scenario<<"\n";return 0;
    }catch(const std::exception&e){std::cerr<<"TEST FAIL: "<<scenario<<": "<<e.what()<<"\n";return 1;}
}

