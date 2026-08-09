while true 
do
	output=$(./codexion 199 2105 100 100 60 17 600 fifo 2>&1) 
	if echo "$output" | grep -q "burned out"; then
       	echo "Burn out detected!" break 
else 
	echo "success!"
	fi 
done
