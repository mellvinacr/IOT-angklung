@app.route('/history')
def history():
   all_sensors = list(mongo.db.sensors.find().sort("timestamp", -1).limit(50))

   return render_template('data-power.html', sensors=all_sensors)
